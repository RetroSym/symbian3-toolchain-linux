#!/bin/sh
# Compiler wrapper for building libstdc++: adds the Symbian defines and headers that abld gives
# to applications, and makes configure's link tests link against the phone's real libraries.
# Called as xcc (C) or xcxx (C++).
P=arm-none-symbianelf; I=${EPOCROOT}epoc32/include; L=${EPOCROOT}epoc32/release/armv5/lib
case $0 in *xcxx) C=$P-g++;; *) C=$P-gcc;; esac
D=$(dirname "$(dirname "$(readlink -f "$0")")")
link=1
for a in "$@"; do
  case $a in
    -c|-E|-S|-M|-MM|-print-*|-dump*|--version|--print-*) link=;;
    -v) $C -v 2>&1 | sed 's/^Thread model: .*/Thread model: posix/' >&2; exit 0;;
  esac
done
set -- -march=armv5t -mthumb -mthumb-interwork -msoft-float -fexceptions \
  -D__SYMBIAN32__ -D__GCCE__ -D__EPOC32__ -D__MARM__ -D__EABI__ -D__MARM_ARMV5__ -D__MARM_THUMB__ \
  -D__MARM_INTERWORK__ -D__SUPPORT_CPP_EXCEPTIONS__ -D__SYMBIAN_STDCPP_SUPPORT__ -D__SYMBIAN_LIBSTDCXX__ \
  -DNDEBUG -D_UNICODE "-D__PRODUCT_INCLUDE__=\"$I/variant/symbian_os.hrh\"" \
  -include "$I/gcce/gcce.h" "$@" -isystem "$D/build/libstdcxx/gthr" -isystem "$D/libstdcxx/compat" -isystem "$I/stdapis" -isystem "$I" -isystem "$I/variant"
if [ -n "$link" ]; then
  set -- "$@" -nostdlib -Wl,-shared,--no-undefined,-e,main "$L/libc.dso" "$L/libm.dso" "$L/libpthread.dso" \
    "$L/euser.dso" "$L/stdnew.dso" "$L/drtaeabi.dso" "$L/dfpaeabi.dso" "$L/drtrvct3_1.dso" "$L/dfprvct3_1.dso" -lsupc++ -lgcc
fi
exec $C "$@"
