/* Copyrigth (c) 2024-2026
 *      Alexander Naumov (alexander_naumov@opensuse.org)
 * Copyright (c) 2013
 *      Mike Gerwitz (mtg@gnu.org)
 * Copyright (c) 2010
 *      Juergen Weigert (jnweiger@immd4.informatik.uni-erlangen.de)
 *      Sadrul Habib Chowdhury (sadrul@users.sourceforge.net)
 * Copyright (c) 2008, 2009
 *      Juergen Weigert (jnweiger@immd4.informatik.uni-erlangen.de)
 *      Michael Schroeder (mlschroe@immd4.informatik.uni-erlangen.de)
 *      Micah Cowan (micah@cowan.name)
 *      Sadrul Habib Chowdhury (sadrul@users.sourceforge.net)
 * Copyright (c) 1993-2002, 2003, 2005, 2006, 2007
 *      Juergen Weigert (jnweiger@immd4.informatik.uni-erlangen.de)
 *      Michael Schroeder (mlschroe@immd4.informatik.uni-erlangen.de)
 * Copyright (c) 1987 Oliver Laumann
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program (see the file COPYING); if not, see
 * https://www.gnu.org/licenses/, or contact Free Software Foundation, Inc.,
 * 51 Franklin Street, Fifth Floor, Boston, MA  02111-1301  USA
 *
 ****************************************************************
 */

#include "config.h"
#include "winmsg.h"
#include "screen.h"
#include "fileio.h"
#include "help.h"
#include "logfile.h"
#include "mark.h"
#include "process.h"
#include "sched.h"

/* TODO: rid global variable (has been renamed to point this out; see commit
 * history) */
WinMsgBuf *g_winmsg;

#define CHRPAD 127

/* maximum limit on MakeWinMsgEv recursion */
#define WINMSG_RECLIMIT 10

#ifndef USE_LOCALE
static const char days[]   = "SunMonTueWedThuFriSat";
static const char months[] = "JanFebMarAprMayJunJulAugSepOctNovDec";
#endif

/* escape char for backtick output */
#define WINMSG_BT_ESC '\005'

typedef struct {
	WinMsgEsc *esc;
	char **src;
	WinMsgBufContext *wmbc;
	WinMsgCond *cond;
	Window *win;
	Event *ev;
	struct tm *tm;
	struct timeval *now;
	int *tick;
	int *qmnumrend;
	int *numpad;
	int *lastpad;
	int padlen;
	int rec;
	bool hide_cur;
} WinMsgParseCtx;

typedef void (*winmsg_esc_handler_t)(WinMsgParseCtx *ctx);
static void _MakeWinMsgEvRec(WinMsgBufContext *, WinMsgCond *, char *, Window *, int *, int);


static char *
pad_expand(WinMsgBuf *winmsg, char *buf, char *p, int numpad, int padlen)
{
	char *pn;
    char *pn2;
	int   i;
    int   r;

	padlen = padlen - (p - buf);	/* space for rent */
	if (padlen < 0)
		padlen = 0;

	pn2 = pn = p + padlen;
	r = winmsg->numrend;
	while (p >= buf) {
		if (r && *p != CHRPAD && p - buf == winmsg->rendpos[r - 1]) {
			winmsg->rendpos[--r] = pn - buf;
			continue;
		}
		*pn-- = *p;
		if (*p-- == CHRPAD) {
			pn[1] = ' ';
			i = numpad > 0 ? (padlen + numpad - 1) / numpad : 0;
			padlen -= i;
			while (i-- > 0)
				*pn-- = ' ';
			numpad--;
			if (r && p - buf == winmsg->rendpos[r - 1])
				winmsg->rendpos[--r] = pn - buf;
		}
	}
	return pn2;
}


int
AddWinMsgRend(WinMsgBuf *winmsg, const char *str, uint64_t r)
{
	if (winmsg->numrend >= MAX_WINMSG_REND || str < winmsg->buf || str >= winmsg->buf + MAXSTR)
		return -1;

	wmb_rendadd(winmsg, r, str - winmsg->buf);
	return 0;
}


static void
winmsg_esc_wflags(WinMsgParseCtx *ctx)
{
	*ctx->wmbc->p = '\0';

	if (ctx->win)
		AddWindowFlags(ctx->wmbc->p, wmbc_bytesleft(ctx->wmbc), ctx->win);

	if (*ctx->wmbc->p)
		wmc_set(ctx->cond);

	wmbc_fastfw0(ctx->wmbc);
}


static void
winmsg_esc_pid(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, "%d", (ctx->esc->flags.plus && display) ? D_userpid : getpid());
}


static void
winmsg_esc_backtick(WinMsgParseCtx *ctx)
{
	Backtick *bt;
	char *btresult;

	if (!(bt = bt_find_id(ctx->esc->num)))
		return;

	/* TODO: not re-entrant; static buffer returned */
	btresult = runbacktick(bt, ctx->tick, ctx->now->tv_sec);
	_MakeWinMsgEvRec(ctx->wmbc, ctx->cond, btresult, ctx->win, ctx->tick, ctx->rec);
}


static void
winmsg_esc_copy_mode(WinMsgParseCtx *ctx)
{
	if (display && ctx->ev && ctx->ev != &D_hstatusev) {	/* Hack */
		/* Is the layer in the current canvas in copy mode? */
		Canvas *cv = (Canvas *)ctx->ev->data;
		if (ctx->ev == &cv->c_captev && cv->c_layer->l_layfn == &MarkLf)
			wmc_set(ctx->cond);
	}
}

static void
winmsg_esc_esc_seen(WinMsgParseCtx *ctx)
{
	if (display && D_ESCseen) {
		wmc_set(ctx->cond);
	}
}

static void
winmsg_esc_focus(WinMsgParseCtx *ctx)
{
	/* small hack (TODO: explain.) */
	if (display && ((ctx->ev && ctx->ev == &D_forecv->c_captev) ||
	                (!ctx->ev && ctx->win && ctx->win == D_fore)))
		ctx->esc->flags.minus ^= 1;

	if (ctx->esc->flags.minus)
		wmc_set(ctx->cond);
}

static void
winmsg_esc_host_name(WinMsgParseCtx *ctx)
{
	if (*wmbc_strcpy(ctx->wmbc, HostName))
		wmc_set(ctx->cond);
}

static void
winmsg_esc_hstatus(WinMsgParseCtx *ctx)
{
	if (!ctx->win || ctx->win->w_hstatus == NULL || *ctx->win->w_hstatus == '\0')
		return;

	_MakeWinMsgEvRec(ctx->wmbc, ctx->cond, ctx->win->w_hstatus, ctx->win, ctx->tick, ctx->rec);
}

static void
winmsg_esc_pad_or_trunc(WinMsgParseCtx *ctx)
{
	/* TODO: encapsulate */
	WinMsgBuf  *winmsg  = ctx->wmbc->buf;
	WinMsgEsc  *esc     = ctx->esc;
	char      **src     = ctx->src;
	int        *numpad  = ctx->numpad;
	int        *lastpad = ctx->lastpad;
	int         padlen  = ctx->padlen;
	uint64_t    r;

	wmbc_putchar(ctx->wmbc, ' ');
	ctx->wmbc->p--; /* TODO: temporary to work with old code */
                    /* TODO anaumov: should be replaced (KISS) */

	if (esc->num || esc->flags.zero || esc->flags.plus || esc->flags.lng || (**src != WINESC_PAD)) {
		/* expand all pads */
		if (esc->flags.minus) {
			esc->num = (esc->flags.plus ? *lastpad : padlen) - esc->num;

			if (!esc->flags.plus && padlen == 0)
				esc->num = ctx->wmbc->p - winmsg->buf;

			esc->flags.plus = 0;

		} else if (!esc->flags.zero) {
			if (**src != WINESC_PAD && esc->num == 0 && !esc->flags.plus)
				esc->num = 100;

			if (esc->num > 100)
				esc->num = 100;

			if (padlen == 0)
				esc->num = ctx->wmbc->p - winmsg->buf;
			else
				esc->num = (padlen - (esc->flags.plus ? *lastpad : 0)) * esc->num / 100;
		}

		if (esc->num < 0)
			esc->num = 0;

		if (esc->flags.plus)
			esc->num += *lastpad;

		if (esc->num > MAXSTR - 1)
			esc->num = MAXSTR - 1;

		if (*numpad)
			ctx->wmbc->p = pad_expand(winmsg, winmsg->buf, ctx->wmbc->p, *numpad, esc->num);

		*numpad = 0;
		if (ctx->wmbc->p - winmsg->buf > esc->num && !esc->flags.lng) {
			int left, trunc;

			if (ctx->wmbc->trunc.pos == -1) {
				ctx->wmbc->trunc.pos = *lastpad;
				ctx->wmbc->trunc.perc = 0;
			}

			trunc = *lastpad + ctx->wmbc->trunc.perc * (esc->num - *lastpad) / 100;
			if (trunc > esc->num)
				trunc = esc->num;
			if (trunc < *lastpad)
				trunc = *lastpad;

			left = ctx->wmbc->trunc.pos - trunc;
			if (left > ctx->wmbc->p - winmsg->buf - esc->num)
				left = ctx->wmbc->p - winmsg->buf - esc->num;

			if (left > 0) {
				if (left + *lastpad > ctx->wmbc->p - winmsg->buf)
					left = ctx->wmbc->p - winmsg->buf - *lastpad;

				if (ctx->wmbc->p - winmsg->buf - *lastpad - left > 0)
					memmove(winmsg->buf + *lastpad, winmsg->buf + *lastpad + left,
						ctx->wmbc->p - winmsg->buf - *lastpad - left);

				ctx->wmbc->p -= left;
				r = winmsg->numrend;
				while (r && winmsg->rendpos[r - 1] > *lastpad) {
					r--;
					winmsg->rendpos[r] -= left;
					if (winmsg->rendpos[r] < *lastpad)
						winmsg->rendpos[r] = *lastpad;
				}

				if (ctx->wmbc->trunc.ellip) {
					if (ctx->wmbc->p - winmsg->buf > *lastpad)
						winmsg->buf[*lastpad] = '.';
					if (ctx->wmbc->p - winmsg->buf > *lastpad + 1)
						winmsg->buf[*lastpad + 1] = '.';
					if (ctx->wmbc->p - winmsg->buf > *lastpad + 2)
						winmsg->buf[*lastpad + 2] = '.';
				}
			}

			if (ctx->wmbc->p - winmsg->buf > esc->num) {
				ctx->wmbc->p = winmsg->buf + esc->num;
				if (ctx->wmbc->trunc.ellip) {
					if (esc->num - 1 >= *lastpad)
						ctx->wmbc->p[-1] = '.';
					if (esc->num - 2 >= *lastpad)
						ctx->wmbc->p[-2] = '.';
					if (esc->num - 3 >= *lastpad)
						ctx->wmbc->p[-3] = '.';
				}

				r = winmsg->numrend;
				while (r && winmsg->rendpos[r - 1] > esc->num)
					winmsg->rendpos[--r] = esc->num;
			}

			ctx->wmbc->trunc.pos = -1;
			ctx->wmbc->trunc.ellip = false;

			if (*lastpad > ctx->wmbc->p - winmsg->buf)
				*lastpad = ctx->wmbc->p - winmsg->buf;
		}

		if (**src == WINESC_PAD) {
			while (ctx->wmbc->p - winmsg->buf < esc->num)
				wmbc_putchar(ctx->wmbc, ' ');

			*lastpad = ctx->wmbc->p - winmsg->buf;
			ctx->wmbc->trunc.pos = -1;
			ctx->wmbc->trunc.ellip = false;
			return; /* ctx->wmbc->p already correctly positioned by wmbc_putchar */
		}
	} else if (padlen) {
		*ctx->wmbc->p = CHRPAD;	/* internal pad representation */
		(*numpad)++;
	}

	ctx->wmbc->p++; /* TODO: temporary; see above */
}

/**
 * Processes rendition
 *
 * The first character of SRC is assumed to be (unverified) the opening brace
 * of the sequence.
 */
static void
winmsg_esc_rend(WinMsgParseCtx *ctx)
{
	char     rbuf[RENDBUF_SIZE];
	uint8_t  i;
	uint64_t r;

	(*ctx->src)++;
	for (i = 0; i < (RENDBUF_SIZE - 1); i++) {
		char c = (*ctx->src)[i];
		if (c && c != WINESC_REND_END)
			rbuf[i] = c;
		else
			break;
	}

	if (((*ctx->src)[i] == WINESC_REND_END) && (ctx->wmbc->buf->numrend < MAX_WINMSG_REND)) {
		r = 0;
		rbuf[i] = '\0';
		if (i != 1 || rbuf[0] != WINESC_REND_POP)
			r = ParseAttrColor(rbuf, 0);
		AddWinMsgRend(ctx->wmbc->buf, ctx->wmbc->p, r);
	}
	*ctx->src += i;
}


static void
winmsg_esc_sess_name(WinMsgParseCtx *ctx)
{
	char *session_name = strchr(SocketName, '.') + 1;

	if (*wmbc_strcpy(ctx->wmbc, session_name))
		wmc_set(ctx->cond);
}


static void
winmsg_esc_trunc_pos(WinMsgParseCtx *ctx)
{
	/* TODO: encapsulate */
	ctx->wmbc->trunc.pos   = wmbc_offset(ctx->wmbc);
	ctx->wmbc->trunc.perc  = (ctx->esc->num > 100) ? 100 : ctx->esc->num;
	ctx->wmbc->trunc.ellip = ctx->esc->flags.lng;
}


static void
winmsg_esc_win_names(WinMsgParseCtx *ctx)
{
	Window *oldfore = NULL;
	size_t  max     = wmbc_bytesleft(ctx->wmbc);

	if (display) {
		oldfore = D_fore;
		D_fore = ctx->win;
	}

	/* TODO: no need to enforce a limit here */
	AddWindows(ctx->wmbc, max - 1,
		ctx->hide_cur
			| (ctx->esc->flags.lng   ? 0 : 2)
			| (ctx->esc->flags.plus  ? 4 : 0)
			| (ctx->esc->flags.minus ? 8 : 0),
		ctx->win ? ctx->win->w_number : -1);

	if (display)
		D_fore = oldfore;

	if (*ctx->wmbc->p)
		wmc_set(ctx->cond);

	wmbc_fastfw0(ctx->wmbc);
}


static void
winmsg_esc_win_names_nocur(WinMsgParseCtx *ctx)
{
	ctx->hide_cur = true;
	winmsg_esc_win_names(ctx);
	ctx->hide_cur = false;
}

static void
winmsg_esc_win_argv(WinMsgParseCtx *ctx)
{
	if (!ctx->win || !ctx->win->w_cmdargs[0])
		return;

	wmbc_printf(ctx->wmbc, "%s", ctx->win->w_cmdargs[0]);
	wmbc_fastfw0(ctx->wmbc);

	if (**ctx->src == WINESC_CMD_ARGS) {
		for (int i = 1; ctx->win->w_cmdargs[i]; i++) {
			wmbc_printf(ctx->wmbc, " %s", ctx->win->w_cmdargs[i]);
			wmbc_fastfw0(ctx->wmbc);
		}
	}
}

static void
winmsg_esc_year_full(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, "%04d", ctx->tm->tm_year + 1900);
}

static void
winmsg_esc_year_short(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, "%02d", ctx->tm->tm_year % 100);
}


static void
winmsg_esc_month_name(WinMsgParseCtx *ctx)
{
#ifdef USE_LOCALE
	strftime(ctx->wmbc, l, (longflg ? "%B" : "%b"), ctx->tm);
#else
	wmbc_printf(ctx->wmbc, "%3.3s", months + 3 * ctx->tm->tm_mon);
#endif
}


static void
winmsg_esc_month_num(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, "%02d", ctx->tm->tm_mon + 1);
}


static void
winmsg_esc_day_name(WinMsgParseCtx *ctx)
{
#ifdef USE_LOCALE
	strftime(ctx->wmbc, l, (longflg ? "%A" : "%a"), ctx->tm);
#else
	wmbc_printf(ctx->wmbc, "%3.3s", days + 3 * ctx->tm->tm_wday);
#endif
}


static void
winmsg_esc_day_num(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, "%02d", ctx->tm->tm_mday % 100);
}


static void
winmsg_esc_ampm_upper(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, ctx->tm->tm_hour >= 12 ? "PM" : "AM");
}


static void
winmsg_esc_ampm_lower(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, ctx->tm->tm_hour >= 12 ? "pm" : "am");
}


static void
winmsg_esc_time_12h(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, ctx->esc->flags.zero ? "%02d:%02d" : "%2d:%02d",
	            (ctx->tm->tm_hour + 11) % 12 + 1, ctx->tm->tm_min);
	if (!*ctx->tick || *ctx->tick > 60)
		*ctx->tick = 60;
}


static void
winmsg_esc_time_24h(WinMsgParseCtx *ctx)
{
	wmbc_printf(ctx->wmbc, ctx->esc->flags.zero ? "%02d:%02d" : "%2d:%02d",
	            ctx->tm->tm_hour, ctx->tm->tm_min);
	if (!*ctx->tick || *ctx->tick > 60)
		*ctx->tick = 60;
}


static void
winmsg_esc_sec(WinMsgParseCtx *ctx)
{
   wmbc_printf(ctx->wmbc, "%02d", ctx->tm->tm_sec);
   /* redraw every second */
   *ctx->tick = 1;
}


static void
winmsg_esc_win_num(WinMsgParseCtx *ctx)
{
	if (ctx->esc->num == 0)
		ctx->esc->num = 1;

	if (!ctx->win)
		wmbc_printf(ctx->wmbc, "%*s", ctx->esc->num, ctx->esc->num > 1 ? "--" : "-");
	else
		wmbc_printf(ctx->wmbc, "%*d", ctx->esc->num, ctx->win->w_number);

	wmc_set(ctx->cond);
}


static void
winmsg_esc_win_count(WinMsgParseCtx *ctx)
{
	if (ctx->esc->num == 0)
		ctx->esc->num = 1;

	if (!ctx->win) {
		wmbc_printf(ctx->wmbc, "%*s", ctx->esc->num, ctx->esc->num > 1 ? "--" : "-");
	} else {
		int count = 0;

		for (Window *w = ctx->win; w; w = w->w_prev_mru) {
			if (ctx->esc->flags.minus) {
				if (w->w_group == ctx->win->w_group && w->w_type != W_TYPE_GROUP) {
					count++;
				}
			} else {
				count++;
			}
		}
		wmbc_printf(ctx->wmbc, "%*d", ctx->esc->num, count);
	}
	wmc_set(ctx->cond);
}


static void
winmsg_esc_win_log_name(WinMsgParseCtx *ctx)
{
	if (ctx->win && ctx->win->w_log && ctx->win->w_log->fp)
		wmbc_printf(ctx->wmbc, "%s", ctx->win->w_log->name);
}


static void
winmsg_esc_win_tty(WinMsgParseCtx *ctx)
{
	if (ctx->win && ctx->win->w_tty[0])
		wmbc_printf(ctx->wmbc, "%s", ctx->win->w_tty);
}


static void
winmsg_esc_win_caret(WinMsgParseCtx *ctx)
{
	if (ctx->win && ctx->win->w_tty[0])
		wmbc_printf(ctx->wmbc, "^");
}


static void
winmsg_esc_win_size(WinMsgParseCtx *ctx)
{
	if (!ctx->win)
		wmbc_printf(ctx->wmbc, "--x--");
	else
		wmbc_printf(ctx->wmbc, "%dx%d", ctx->win->w_width, ctx->win->w_height);
}


static void
winmsg_esc_win_title(WinMsgParseCtx *ctx)
{
	if (!ctx->win)
		return;

	if (*wmbc_strcpy(ctx->wmbc, ctx->win->w_title))
		wmc_set(ctx->cond);
}


static void
winmsg_esc_win_group(WinMsgParseCtx *ctx)
{
	if (!ctx->win || !ctx->win->w_group)
		return;

	if (*wmbc_strcpy(ctx->wmbc, ctx->win->w_group->w_title))
		wmc_set(ctx->cond);
}


static void
winmsg_esc_cond(WinMsgParseCtx *ctx)
{
	if (wmc_is_active(ctx->cond)) {
		bool chg;
		ctx->wmbc->p = ctx->wmbc->buf->buf + wmc_end(ctx->cond, wmbc_offset(ctx->wmbc), &chg);

		if (chg)
			ctx->wmbc->buf->numrend = *ctx->qmnumrend;

		wmc_deinit(ctx->cond);
		return;
	}
	wmc_init(ctx->cond, wmbc_offset(ctx->wmbc));
	*ctx->qmnumrend = ctx->wmbc->buf->numrend;
}


static void
winmsg_esc_cond_else(WinMsgParseCtx *ctx)
{
	if (wmc_is_active(ctx->cond)) {
		bool chg;
		ctx->wmbc->p = ctx->wmbc->buf->buf + wmc_else(ctx->cond, wmbc_offset(ctx->wmbc), &chg);

		/* if the true branch was discarded, restore to previous rendition
		 * state; otherwise, we're keeping it, so update the rendition state */
		if (chg)
			ctx->wmbc->buf->numrend = *ctx->qmnumrend;
		else
			*ctx->qmnumrend = ctx->wmbc->buf->numrend;
	}
}


static const winmsg_esc_handler_t
winmsg_esc_handlers[256] = {
	[WINESC_TIME]            = winmsg_esc_time_12h,
	[WINESC_time]            = winmsg_esc_time_24h,
	[WINESC_HOUR]            = winmsg_esc_ampm_upper,
	[WINESC_hour]            = winmsg_esc_ampm_lower,
	[WINESC_DAY]             = winmsg_esc_day_name,
	[WINESC_day]             = winmsg_esc_day_num,
	[WINESC_MONTH]           = winmsg_esc_month_name,
	[WINESC_month]           = winmsg_esc_month_num,
	[WINESC_YEAR]            = winmsg_esc_year_full,
	[WINESC_year]            = winmsg_esc_year_short,
	[WINESC_SEC]             = winmsg_esc_sec,
	[WINESC_COND]            = winmsg_esc_cond,
	[WINESC_COND_ELSE]       = winmsg_esc_cond_else,
	[WINESC_HSTATUS]         = winmsg_esc_hstatus,
	[WINESC_BACKTICK]        = winmsg_esc_backtick,
	[WINESC_CMD]             = winmsg_esc_win_argv,
	[WINESC_CMD_ARGS]        = winmsg_esc_win_argv,
	[WINESC_WIN_NAMES]       = winmsg_esc_win_names,
	[WINESC_WIN_NAMES_NOCUR] = winmsg_esc_win_names_nocur,
	[WINESC_WFLAGS]          = winmsg_esc_wflags,
	[WINESC_WIN_TITLE]       = winmsg_esc_win_title,
	[WINESC_WIN_GROUP]       = winmsg_esc_win_group,
	[WINESC_REND_START]      = winmsg_esc_rend,
	[WINESC_HOST]            = winmsg_esc_host_name,
	[WINESC_SESS_NAME]       = winmsg_esc_sess_name,
	[WINESC_PID]             = winmsg_esc_pid,
	[WINESC_FOCUS]           = winmsg_esc_focus,
	[WINESC_COPY_MODE]       = winmsg_esc_copy_mode,
	[WINESC_ESC_SEEN]        = winmsg_esc_esc_seen,
	[WINESC_TRUNC_POS]       = winmsg_esc_trunc_pos,
	[WINESC_PAD]             = winmsg_esc_pad_or_trunc,
	[WINESC_TRUNC]           = winmsg_esc_pad_or_trunc,
	[WINESC_WIN_SIZE]        = winmsg_esc_win_size,
	[WINESC_WIN_NUM]         = winmsg_esc_win_num,
	[WINESC_WIN_COUNT]       = winmsg_esc_win_count,
	[WINESC_WIN_LOGNAME]     = winmsg_esc_win_log_name,
	[WINESC_WIN_TTY]         = winmsg_esc_win_tty,
	[WINESC_WIN_CARET]       = winmsg_esc_win_caret,
};


static void
_MakeWinMsgEvRec(WinMsgBufContext *wmbc, WinMsgCond *cond, char *str,
                             Window *win, int *tick, int rec)
{
	int oldtick = *tick;
	WinMsgBuf *tmp = wmb_create();

	if (tmp == NULL)
		Panic(0, "%s", strnomem);

	/* create message in a new buffer and merge into our own */
	MakeWinMsgEv(tmp, str, win, WINMSG_BT_ESC, 0, NULL, rec + 1);
	if (*wmbc_mergewmb(wmbc, tmp))
		wmc_set(cond);

	/* TODO: handle some other way; not re-entrant */
	if (!*tick || oldtick < *tick)
		*tick = oldtick;

	wmb_free(tmp);
}

/* TODO: const char *str for safety and reassurance */
char *
MakeWinMsgEv(WinMsgBuf *winmsg, char *str, Window *win,
                   int chesc, int padlen, Event *ev, int rec)
{
	static int tick;
	int qmnumrend = 0;
	int numpad = 0;
	int lastpad = 0;
	WinMsgBufContext *wmbc;
	WinMsgEsc esc;
	WinMsgCond *cond;

	struct tm *tm;
	struct timeval now;
	tm = 0;
	gettimeofday(&now, NULL);
	time_t nowsec = now.tv_sec;
	tm = localtime(&nowsec);

	/* TODO: temporary to work into existing code */
	if (winmsg == NULL) {
		if (g_winmsg == NULL) {
			if ((g_winmsg = wmb_create()) == NULL)
				Panic(0, "%s", strnomem);
		}
		winmsg = g_winmsg;
	}

	if (rec > WINMSG_RECLIMIT)
		return winmsg->buf;

	cond = calloc(1, sizeof(WinMsgCond));
	if (cond == NULL)
		Panic(0, "%s", strnomem);

	/* set to sane state (clear garbage) */
	wmc_deinit(cond);

	/* TODO: we can get rid of this once winmsg is properly handled by caller */
	if (winmsg->numrend > 0)
		winmsg->numrend = 0;

	wmb_reset(winmsg);
	wmbc = wmbc_create(winmsg);

	if (wmbc == NULL)
		Panic(0, "%s", strnomem);

	tick = 0;
	gettimeofday(&now, NULL);

	char *s = str;
	WinMsgParseCtx ctx = {
		.esc       = &esc,
		.src       = &s,
		.wmbc      = wmbc,
		.cond      = cond,
		.win       = win,
		.ev        = ev,
		.tm        = tm,
		.now       = &now,
		.tick      = &tick,
		.qmnumrend = &qmnumrend,
		.numpad    = &numpad,
		.lastpad   = &lastpad,
		.padlen    = padlen,
		.rec       = rec,
		.hide_cur  = false,
	};

	for (; *s; s++) {
		if (*s != chesc) {
			if ((chesc == '%') && (*s == '^')) {
				s++;
				if (*s != '^' && *s >= 64)
					wmbc_putchar(wmbc, *s & 0x1f);
				continue;
			}
			wmbc_putchar(wmbc, *s);
			continue;
		}

		if (*++s == chesc)	/* double escape ? */
			continue;

		/* initialize escape */
		if ((esc.flags.plus  = (*s == '+')) != 0)
			s++;
		if ((esc.flags.minus = (*s == '-')) != 0)
			s++;
		if ((esc.flags.zero  = (*s == '0')) != 0)
			s++;

		esc.num = 0;
		while (*s >= '0' && *s <= '9')
			esc.num = esc.num * 10 + (*s++ - '0');
		if ((esc.flags.lng = (*s == 'L')) != 0)
			s++;

		if (!tick || tick > 3600)
			tick = 3600;

		winmsg_esc_handler_t handler = winmsg_esc_handlers[(unsigned char)*s];
		if (handler)
			handler(&ctx);
	}
	if (wmc_is_active(cond) && !wmc_is_set(cond))
		wmbc->p = wmbc->buf->buf + wmc_end(cond, wmbc_offset(wmbc), NULL) + 1;
	wmbc_putchar(wmbc, '\0' );
	wmbc->p--; /* TODO: temporary to work with old code */
	if (numpad) {
		if (padlen > MAXSTR - 1)
			padlen = MAXSTR - 1;
		pad_expand(winmsg, winmsg->buf, wmbc->p, numpad, padlen);
	}
	if (ev) {
		evdeq(ev);	/* just in case */
		ev->timeout = 0;
	}
	if (ev && tick) {
		now.tv_usec = 100000;
		if (tick == 1)
			now.tv_sec++;
		else
			now.tv_sec += tick - (now.tv_sec % tick);
		ev->timeout = (now.tv_sec * 1000 + now.tv_usec / 1000);
	}
	free(cond);
	wmbc_free(wmbc);
	return winmsg->buf;
}


char *
MakeWinMsg(char *s, Window *win, int esc)
{
	return MakeWinMsgEv(NULL, s, win, esc, 0, NULL, 0);
}


static int
WindowChangedCheck(char *s, WinMsgEscapeChar what, int *hp)
{
	int h = 0;
	int l;
	while (*s) {
		if (*s++ != (hp ? '%' : '\005'))
			continue;
		l = 0;
		s += (*s == '+');
		s += (*s == '-');
		while (*s >= '0' && *s <= '9')
			s++;
		if (*s == 'L') {
			s++;
			l = 0x100;
		}
		if (*s == WINESC_HSTATUS)
			h = 1;
		if (*s == (char)what || ((*s | l) == (int)what))
			break;
		if (*s)
			s++;
	}
	if (hp)
		*hp = h;
	return *s ? 1 : 0;
}


void
WindowChanged(Window *win, WinMsgEscapeChar what)
{
	int inwstr, inhstr, inlstr;
	int inwstrh = 0, inhstrh = 0, inlstrh = 0;
	int got, ox, oy;
	Display *olddisplay = display;
	Canvas *cv;

	if (what == WINESC_WFLAGS) {
		WindowChanged(NULL, WINESC_WIN_NAMES | 0x100);
		WindowChanged(NULL, WINESC_WIN_NAMES_NOCUR | 0x100);
	}

	if (what) {
		inwstr = WindowChangedCheck(captionstring, what, &inwstrh);
		inhstr = WindowChangedCheck(hstatusstring, what, &inhstrh);
		inlstr = WindowChangedCheck(wliststr, what, &inlstrh);
	} else {
		inwstr = inhstr = 0;
		inlstr = 1;
	}

	if (win == NULL) {
		for (display = displays; display; display = display->d_next) {
			ox = D_x;
			oy = D_y;
			for (cv = D_cvlist; cv; cv = cv->c_next) {
				if (inlstr
				    || (inlstrh && win && win->w_hstatus && *win->w_hstatus
					&& WindowChangedCheck(win->w_hstatus, what, NULL)))
					WListUpdatecv(cv, NULL);
				win = Layer2Window(cv->c_layer);
				if (inwstr
				    || (inwstrh && win && win->w_hstatus && *win->w_hstatus
					&& WindowChangedCheck(win->w_hstatus, what, NULL))) {
					if (captiontop) {
						if (cv->c_ys - 1 >= 0)
							RefreshLine(cv->c_ys - 1, 0, D_width -1 , 0);
					} else {
						if (cv->c_ye + 1 < D_height)
							RefreshLine(cv->c_ye + 1, 0, D_width - 1, 0);
					}
				}
			}
			win = D_fore;
			if (inhstr
			    || (inhstrh && win && win->w_hstatus && *win->w_hstatus
				&& WindowChangedCheck(win->w_hstatus, what, NULL)))
				RefreshHStatus();
			if (ox != -1 && oy != -1)
				GotoPos(ox, oy);
		}
		display = olddisplay;
		return;
	}

	if (win->w_hstatus && *win->w_hstatus && (inwstrh || inhstrh || inlstrh)
	    && WindowChangedCheck(win->w_hstatus, what, NULL)) {
		inwstr |= inwstrh;
		inhstr |= inhstrh;
		inlstr |= inlstrh;
	}

	if (!inwstr && !inhstr && !inlstr)
		return;

	for (display = displays; display; display = display->d_next) {
		got = 0;
		ox = D_x;
		oy = D_y;
		for (cv = D_cvlist; cv; cv = cv->c_next) {
			if (inlstr)
				WListUpdatecv(cv, win);
			if (Layer2Window(cv->c_layer) != win)
				continue;
			got = 1;
			if (inwstr) {
				if (captiontop) {
					if (cv->c_ys -1 >= 0)
						RefreshLine(cv->c_ys - 1, 0, D_width - 1, 0);
				} else {
					if (cv->c_ye + 1 < D_height)
						RefreshLine(cv->c_ye + 1, 0, D_width - 1, 0);
				}
			}
		}

		if (got && inhstr && win == D_fore)
			RefreshHStatus();
		if (ox != -1 && oy != -1)
			GotoPos(ox, oy);
	}
	display = olddisplay;
}
