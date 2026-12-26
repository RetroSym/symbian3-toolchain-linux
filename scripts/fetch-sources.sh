#!/bin/sh
# Compiler sources and the two upstream repos, pinned and checksum-verified.
set -e
TOP=$(cd "$(dirname "$0")/.." && pwd); mkdir -p "$TOP/src" "$TOP/downloads"
repo() { [ -d "$TOP/src/$1" ] || git clone -q "$2" "$TOP/src/$1"; git -C "$TOP/src/$1" checkout -q "$3"; }
repo gnupoc-package https://github.com/mstorsjo/gnupoc-package d3ddaf58c734ad3ab34dc60a012f9d4768a9ed3e
repo GCC4Symbian https://github.com/fedor4ever/GCC4Symbian fe1b15a1c25716d5c515f12593080d58f14d4c3f
cd "$TOP/downloads"; G=https://gcc.gnu.org/pub/gcc
for u in $G/releases/gcc-12.1.0/gcc-12.1.0.tar.xz https://ftp.gnu.org/gnu/binutils/binutils-2.35.tar.xz \
  $G/infrastructure/gmp-6.1.0.tar.bz2 $G/infrastructure/mpc-1.2.1.tar.gz \
  $G/infrastructure/mpfr-4.1.0.tar.bz2 $G/infrastructure/isl-0.16.1.tar.bz2; do
  [ -f "${u##*/}" ] || { curl -fL --retry 5 -o "${u##*/}.part" "$u" && mv "${u##*/}.part" "${u##*/}"; }
done
sha256sum -c "$TOP/SHA256SUMS"
