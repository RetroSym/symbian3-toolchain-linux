#!/bin/sh
# Full (hosted) libstdc++ from GCC 12.1 on top of the phone's Open C libraries.
# Needs the compiler and the SDK (build-gcc.sh, install-sdk.sh) first.
set -e
TOP=$(cd "$(dirname "$0")/.." && pwd); . "$TOP/env.sh"
J=${JOBS:-2}; T=arm-none-symbianelf; B=$TOP/build/libstdcxx; G=$B/gcc-12.1.0; L=$G/libstdc++-v3
mkdir -p "$B/bin" "$B/obj"
if [ ! -f "$L/configure" ]; then
  tar xf "$TOP/downloads/gcc-12.1.0.tar.xz" -C "$B"
fi
if [ ! -f "$L/.symbian-patched" ]; then
  mkdir -p "$L/config/os/symbian"
  # hosted is off for symbianelf upstream; os dir + the generic feature checks turn it on
  sed -i 's/^\tarm\*-\*-symbianelf\*)$/\tno-such-host)/; s/^  arm\*-\*-symbianelf\*)$/  no-such-host)/;
          s/^  \*-linux\* | \*-uclinux\* | \*-gnu\* |/  *-symbianelf* | *-linux* | *-uclinux* | *-gnu* |/' "$L/configure"
  test "$(grep -c 'no-such-host)' "$L/configure")" = 2; grep -q '^  \*-symbianelf\* | ' "$L/configure"
  sed -i 's#^  qnx6\.\[12\]\*)#  symbianelf*)\n    os_include_dir="os/symbian"\n    ;;\n&#' "$L/configure.host"
  grep -q 'os/symbian' "$L/configure.host"
  for p in "$TOP"/libstdcxx/patches/*.patch; do [ ! -f "$p" ] || patch -d "$L" -p1 < "$p"; done
  # configure forces weak references on; Symbian's DLL loader has none
  sed -i 's/^#include "gthr-default.h"$/#undef GTHREAD_USE_WEAK\n#define GTHREAD_USE_WEAK 0\n&/' "$G/libgcc/gthr.h"
  grep -q '^#undef GTHREAD_USE_WEAK' "$G/libgcc/gthr.h"
  patch -d "$G" -p1 < "$TOP/libstdcxx/patches/gcc/gthr-posix.patch"
  # This target hides symbols by default; without this, every DLL would export the whole library
  grep -rlE '#pragma GCC visibility (push|pop)' "$L/include" "$L/libsupc++" "$L/src" "$G"/libgcc/gthr*.h |
    xargs sed -i -E '/^# *pragma GCC visibility (push|pop)/d'
  touch "$L/.symbian-patched"
fi
cp -p "$TOP"/libstdcxx/os/* "$L/config/os/symbian/"
for n in xcc xcxx; do ln -sf ../../../libstdcxx/cxx-wrapper.sh "$B/bin/$n"; done
mkdir -p "$B/gthr"; cp "$G/libgcc/gthr-posix.h" "$B/gthr/gthr-default.h"
cd "$B/obj"
if [ ! -f Makefile ]; then
  CC=$B/bin/xcc CXX=$B/bin/xcxx CPP="$B/bin/xcc -E" CXXCPP="$B/bin/xcxx -E" \
  AR=$T-ar RANLIB=$T-ranlib AS=$T-as LD=$T-ld NM=$T-nm STRIP=$T-strip \
  CFLAGS="-O2 -ffunction-sections -fdata-sections" CXXFLAGS="-O2 -ffunction-sections -fdata-sections" \
  "$L/configure" --host=$T --build=x86_64-pc-linux-gnu --target=$T --with-cross-host=x86_64-pc-linux-gnu \
    --prefix="$B/inst" --enable-hosted-libstdcxx --enable-threads=posix --enable-clocale=generic \
    --disable-multilib --disable-shared --disable-nls --disable-libstdcxx-pch --disable-werror --disable-libstdcxx-visibility \
    --enable-libstdcxx-time=yes --with-gxx-include-dir="$B/inst/include"
fi
[ -z "$CONFIGURE_ONLY" ] || exit 0
make -j"$J" MAKEINFO=true
make install MAKEINFO=true > install.log

# libstdcxx.lib = libstdc++ + src/*.cc + thread-local storage, minus the exception and type-info
# runtime: every program must share the phone's own (drtaeabi.dll, stdnew.dll) with the system DLLs.
A=$B/pack; mkdir -p "$A"; rm -f "${A:?}"/*.o; LIB=$A/libstdcxx.lib
cp "$B/obj/src/.libs/libstdc++.a" "$LIB"
$T-ar d "$LIB" $(cd "$B/obj/libsupc++" && ls *.o | grep -vxE \
  '(atexit_thread|atomicity|bad_array_length|bad_array_new|guard|guard_error|hash_bytes|cp-demangle|(new|del)_op.*a.*|del_opvs)\.o')
for f in "$TOP"/libstdcxx/src/*.cc; do
  "$B/bin/xcxx" -std=gnu++17 -O2 -ffunction-sections -Wall -Wno-deprecated-declarations -I"$B/inst/include" -I"$B/inst/include/$T" \
    -c "$f" -o "$A/$(basename "$f" .cc).o"
done
"$B/bin/xcc" -O2 -D_PTHREADS -I"$TOP/libstdcxx/emutls" -I"$G/libgcc" -c "$G/libgcc/emutls.c" -o "$A/emutls_symbian.o"
$T-ar rcs "$LIB" "$A"/*.o
python3 "$TOP/scripts/hide-symbols.py" "$LIB"

I=${EPOCROOT}epoc32/include/libstdcxx
if [ -e "$I" ]; then rm -r "${I:?}"; fi
cp -r "$B/inst/include" "$I"; cp -r "$TOP/libstdcxx/compat" "$I/symbian"
cp "$LIB" "${EPOCROOT}epoc32/release/armv5/urel/"
# debug builds (abld build gcce udeb) take it from there
cp "$LIB" "${EPOCROOT}epoc32/release/armv5/udeb/" 2>/dev/null || true
echo "C++ standard library ready: ${EPOCROOT}epoc32/release/armv5/urel/libstdcxx.lib"
