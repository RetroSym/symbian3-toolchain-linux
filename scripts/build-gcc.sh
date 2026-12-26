#!/bin/sh
# binutils 2.35 + GCC 12.1.0 for arm-none-symbianelf, after fedor4ever/GCC4Symbian.
# JOBS=2 by default: GCC needs about 1 GB of memory per job.
set -e
TOP=$(cd "$(dirname "$0")/.." && pwd)
J=${JOBS:-2}; TARGET=arm-none-symbianelf; PREFIX=$TOP/toolchain
D=$TOP/downloads; G4S=$TOP/src/GCC4Symbian; S=$TOP/build
mkdir -p "$S" "$TOP/logs"; cd "$S"
[ ! -f "$PREFIX/.gcc-done" ] || { echo "already built: $PREFIX"; exit 0; }
# these sources predate the C23 / C++20 defaults of current host compilers
export CC="gcc -std=gnu17" CXX="g++ -std=gnu++14" CFLAGS="-O2 -g0 -w" CXXFLAGS="-O2 -g0 -w"
PATH=$PREFIX/bin:$PATH; export PATH MAKEINFO=true

[ -d binutils-2.35 ] || tar xf "$D/binutils-2.35.tar.xz"
if [ ! -x "$PREFIX/bin/$TARGET-ld" ]; then
  mkdir -p b-binutils; cd b-binutils
  [ -f Makefile ] || ../binutils-2.35/configure --target=$TARGET --prefix="$PREFIX" \
    --disable-nls --disable-shared --disable-werror --disable-gdb --enable-multilib
  make -j"$J" MAKEINFO=true; make install-strip MAKEINFO=true; cd ..
fi

if [ ! -d gcc-12.1.0 ]; then
  mkdir -p x; tar xf "$D/gcc-12.1.0.tar.xz" -C x
  for a in gmp-6.1.0.tar.bz2 mpc-1.2.1.tar.gz mpfr-4.1.0.tar.bz2 isl-0.16.1.tar.bz2; do
    tar xf "$D/$a" -C x/gcc-12.1.0; n=${a%%.tar*}; mv "x/gcc-12.1.0/$n" "x/gcc-12.1.0/${n%%-*}"
  done
  cp "$G4S/build-data/GCC-12.1.0/libgcov-driver.c" x/gcc-12.1.0/libgcc/
  mv x/gcc-12.1.0 .
fi
mkdir -p "$PREFIX/$TARGET"; cp -r "$G4S/sys-include" "$PREFIX/$TARGET/"
# --disable-tls: Symbian's loader has no TLS segments, so thread_local uses __emutls_get_address
mkdir -p b-gcc; cd b-gcc
[ -f Makefile ] || ../gcc-12.1.0/configure --target=$TARGET --prefix="$PREFIX" \
  --without-headers --with-newlib --enable-languages=c,c++ --enable-interwork --enable-multilib \
  --enable-long-long --disable-tls --enable-wchar_t --enable-c99 --with-dwarf2 \
  --with-static-standard-libraries --disable-hosted-libstdcxx --disable-libstdcxx-pch \
  --disable-shared --disable-threads --disable-nls --disable-lto --disable-libssp --disable-libquadmath
make -j"$J" all-gcc MAKEINFO=true
make -j"$J" all-target-libgcc MAKEINFO=true
make install-strip-gcc install-target-libgcc MAKEINFO=true
# full libstdc++ cannot build without a libc; libsupc++ is the part that is needed
make -k -j"$J" all-target-libstdc++-v3 MAKEINFO=true || echo "libstdc++: partial build"
make -k install-target-libstdc++-v3 MAKEINFO=true || echo "libstdc++: partial install"
"$PREFIX/bin/$TARGET-gcc" --version | head -1
find "$PREFIX" -name 'libgcc.a' -o -name 'libsupc++.a'
touch "$PREFIX/.gcc-done"
