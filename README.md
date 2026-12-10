# ![](https://raw.githubusercontent.com/alexander-naumov/gnu-screen/main/favicon.png) GNU Screen - screen manager with VT100/ANSI terminal emulation

[![#screen on libera.chat](https://img.shields.io/badge/IRC-%23screen-blue)](https://kiwiirc.com/nextclient/irc.libera.chat/#screen)
[![License](https://img.shields.io/github/license/alexander-naumov/gnu-screen)](https://github.com/alexander-naumov/gnu-screen/COPYING)
[![Buid Status](https://app.travis-ci.com/alexander-naumov/gnu-screen.svg?branch=main&status=started)](https://app.travis-ci.com/github/alexander-naumov/gnu-screen)
[![Functional test](https://github.com/alexander-naumov/gnu-screen/actions/workflows/test.yml/badge.svg)](https://github.com/alexander-naumov/gnu-screen/actions/workflows/test.yml)
[![build result](https://build.opensuse.org/projects/openSUSE:Factory/packages/screen/badge.svg?type=default)](https://build.opensuse.org/package/show/openSUSE:Factory/screen)
[![ML](https://img.shields.io/badge/mailing%20list-screen%20devel@gnu.org-blue)](https://lists.gnu.org/mailman/listinfo/screen-devel)

Screen is a full-screen window manager that multiplexes a physical
terminal between several processes (typically interactive shells).
Each virtual terminal provides the functions of a DEC VT100 terminal
and, in addition, several control functions from the ISO 6429
(ECMA 48, ANSI X3.64) and ISO 2022 standards (e.g. insert/delete
line and support for  multiple character sets).
There is a scrollback history buffer for each virtual terminal and
a copy-and-paste mechanism that allows moving text regions between
windows.

<table>
  <tr>
    <th><code>OS</code></th>
    <th><code>x86_64</code></th>
    <th><code>aarch64</code></th>
    <th><code>riscv64</code></th>
  </tr>

  <!-- Ubuntu -->
  <tr>
    <td><h2><a href="https://ubuntu.com">Ubuntu</a></h2><br>
      <a href="https://ubuntu.com/developers/docs/reference/availability/llvm/">clang</a> and GCC build
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_26_04_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_26_04_x86_64.yml/badge.svg" alt="Ubuntu 26.04"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_24_04_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_24_04_x86_64.yml/badge.svg" alt="Ubuntu 24.04"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_22_04_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_22_04_x86_64.yml/badge.svg" alt="Ubuntu 22.04"></a>
    </td>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_26_04_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_26_04_aarch64.yml/badge.svg" alt="Ubuntu 26.04"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_24_04_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_24_04_aarch64.yml/badge.svg" alt="Ubuntu 24.04"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_22_04_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_22_04_aarch64.yml/badge.svg" alt="Ubuntu 22.04"></a>
    </td>
    <td align="center"><!-- riscv64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_26_04_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_26_04_riscv64.yml/badge.svg" alt="Ubuntu 26.04"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_24_04_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_24_04_riscv64.yml/badge.svg" alt="Ubuntu 24.04"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_22_04_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/ubuntu_22_04_riscv64.yml/badge.svg" alt="Ubuntu 22.04"></a>
    </td>
  </tr>

  <!-- Alpine -->
  <tr>
    <td><h2><a href="https://alpinelinux.org">Alpine Linux</a></h2><br>
       GCC build<br>with <a href="https://musl.libc.org/">musl libc</a><br>(--disable-pam)
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_25_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_25_x86_64.yml/badge.svg" alt="Alpine 3.25"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_24_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_24_x86_64.yml/badge.svg" alt="Alpine 3.24"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_23_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_23_x86_64.yml/badge.svg" alt="Alpine 3.23"></a>
    </td>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_25_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_25_aarch64.yml/badge.svg" alt="Alpine 3.25"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_24_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_24_aarch64.yml/badge.svg" alt="Alpine 3.24"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_23_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_23_aarch64.yml/badge.svg" alt="Alpine 3.23"></a>
    </td>
    <td align="center"><!-- riscv64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_25_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_25_riscv64.yml/badge.svg" alt="Alpine 3.25"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_24_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_24_riscv64.yml/badge.svg" alt="Alpine 3.24"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_23_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/alpine_3_23_riscv64.yml/badge.svg" alt="Alpine 3.23"></a>
    </td>
  </tr>

 <!-- fedora -->
  <tr>
    <td><h2><a href="https://fedoraproject.org">fedora</a></h2><br>
      clang and GCC build
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-45-x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-45-x86_64.yml/badge.svg" alt="fedora 45"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-44-x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-44-x86_64.yml/badge.svg" alt="fedora 44"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-43-x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-43-x86_64.yml/badge.svg" alt="fedora 43"></a>
    </td>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-45-aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-45-aarch64.yml/badge.svg" alt="fedora 45"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-44-aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-44-aarch64.yml/badge.svg" alt="fedora 44"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-43-aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-43-aarch64.yml/badge.svg" alt="fedora 43"></a>
    </td>
    <td align="center"><!-- riscv64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-45-riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-45-riscv64.yml/badge.svg" alt="fedora 45"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-44-riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-44-riscv64.yml/badge.svg" alt="fedora 44"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-43-riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/fedora-43-riscv64.yml/badge.svg" alt="fedora 43"></a>
    </td>
  </tr>

  <!-- macOS -->
  <tr>
    <td><h2><a href="https://www.apple.com/uk/os/macos/">macOS</a></h2><br>
      clang build<br>(--disable-pam)
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_15_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_15_x86_64.yml/badge.svg" alt="macOS 15"></a>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_26_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_26_aarch64.yml/badge.svg" alt="macOS 26"></a><br>
    <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_15_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_15_aarch64.yml/badge.svg" alt="macOS 15"></a><br>
    <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_14_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/macos_14_aarch64.yml/badge.svg" alt="macOS 14"></a>
    </td>
    <td></td>
  </tr>

  <!-- FreeBSD -->
  <tr>
    <td><h2><a href="https://freebsd.org">FreeBSD</a></h2><br>
      clang and GCC build
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_15_0_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_15_0_x86_64.yml/badge.svg" alt="FreeBSD 15.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_4_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_4_x86_64.yml/badge.svg" alt="FreeBSD 14.4"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_3_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_3_x86_64.yml/badge.svg" alt="FreeBSD 14.3"></a>
    </td>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_15_0_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_15_0_aarch64.yml/badge.svg" alt="FreeBSD 15.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_4_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_4_aarch64.yml/badge.svg" alt="FreeBSD 14.4"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_3_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/freebsd_14_3_aarch64.yml/badge.svg" alt="FreeBSD 14.3"></a>
    </td>
    <td align="center"><!-- riscv64 -->
    </td>
  </tr>

  <!-- OpenBSD -->
  <tr>
    <td><h2><a href="https://openbsd.org">OpenBSD</a></h2><br>
      <a href="https://man.openbsd.org/clang.1">clang</a> build<br>(--disable-pam)
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_8_0_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_8_0_x86_64.yml/badge.svg" alt="OpenBSD 8.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_9_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_9_x86_64.yml/badge.svg" alt="OpenBSD 7.9"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_8_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_8_x86_64.yml/badge.svg" alt="OpenBSD 7.8"></a>
    </td>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_8_0_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_8_0_aarch64.yml/badge.svg" alt="OpenBSD 8.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_9_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_9_aarch64.yml/badge.svg" alt="OpenBSD 7.9"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_8_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_8_aarch64.yml/badge.svg" alt="OpenBSD 7.8"></a>
    </td>
    <td align="center"><!-- riscv64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_8_0_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_8_0_riscv64.yml/badge.svg" alt="OpenBSD 8.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_9_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_9_riscv64.yml/badge.svg" alt="OpenBSD 7.9"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_8_riscv64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/openbsd_7_8_riscv64.yml/badge.svg" alt="OpenBSD 7.8"></a>
    </td>
  </tr>

  <!-- NetBSD -->
  <tr>
    <td><h2><a href="https://netbsd.org">NetBSD</a></h2><br>
      clang build
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_1_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_1_x86_64.yml/badge.svg" alt="NetBSD 11.1"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_0_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_0_x86_64.yml/badge.svg" alt="NetBSD 11.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_10_2_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_10_2_x86_64.yml/badge.svg" alt="NetBSD 10.2"></a>
    </td>
    <td align="center"><!-- aarch64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_1_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_1_aarch64.yml/badge.svg" alt="NetBSD 11.1"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_0_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_11_0_aarch64.yml/badge.svg" alt="NetBSD 11.0"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_10_2_aarch64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/netbsd_10_2_aarch64.yml/badge.svg" alt="NetBSD 10.2"></a>
    </td>
    <td></td>
  </tr>

  <!-- OmniOS -->
  <tr>
    <td><h2><a href="https://omnios.org">OmniOS</a></h2><br>
      GCC build <br>(--disable-pam)
    </td>
    <td align="center"><!-- x86_64 -->
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/omnios_r151060_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/omnios_r151060_x86_64.yml/badge.svg" alt="OmniOS r151060"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/omnios_r151058_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/omnios_r151058_x86_64.yml/badge.svg" alt="OmniOS r151058"></a><br>
      <a href="https://github.com/alexander-naumov/gnu-screen/actions/workflows/omnios_r151056_x86_64.yml">
        <img src="https://github.com/alexander-naumov/gnu-screen/actions/workflows/omnios_r151056_x86_64.yml/badge.svg" alt="OmniOS r151056">
    </td>
    <td></td>
    <td></td>
  </tr>
</table>

<img align="center" src="screenshot.png" height="550">

This project is just a sandbox for experiments with screen's sources.
Please use official GNU git-repo. Source code here can be *very* broken.
