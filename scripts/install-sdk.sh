#!/bin/sh
# Unpacks and patches the Symbian^3 SDK into sdk/ (EPOCROOT) and adapts it to GCC 12.
set -e
TOP=$(cd "$(dirname "$0")/.." && pwd)
W=$TOP/build/sdks; SDK=$TOP/sdk; T=$SDK/epoc32/tools
if [ ! -f "$SDK/.installed" ]; then
  if [ -e "$SDK" ]; then echo "unfinished $SDK: move it away first"; exit 1; fi
  mkdir -p "$TOP/build"
  [ -d "$W" ] || cp -r "$TOP/src/gnupoc-package/sdks" "$W"
  # GnuPoc's bundled unshield is a 32-bit binary; use the system one
  mv "$W/unshield" "$W/unshield.bundled" 2>/dev/null || true
  (cd "$W" && ./install_gnupoc_symbian3 "$TOP/downloads/symbian_3_sdk_v1_0_en.zip" "$SDK")
  test -f "$T/bldmake.pl"; test -f "$SDK/epoc32/include/e32std.h"
  # defined(%hash) / defined(@array) is an error in modern perl
  find "$T" \( -name '*.pm' -o -name '*.pl' \) -exec perl -pi -e \
    's/\bdefined\s*\(\s*([%@])/(\1/g; s/\bdefined\s+([%@])/\1/g' {} +
  touch "$SDK/.installed"
fi
# GCC 12 defaults to C++17, which rejects old Symbian code; override per project with
# "OPTION GCCE -std=gnu++17" in the .mmp
MK=$T/compilation_config/gcce.mk
sed -i 's/^CPP_LANG_OPTION=-x c++.*/CPP_LANG_OPTION=-x c++ -Wno-ctor-dtor-privacy -Wno-attributes $(if $(findstring -std=,$(OTHEROPTIONS)),,-std=gnu++98)/' "$MK"
grep -q '^CPP_LANG_OPTION=.*findstring -std=' "$MK"
# These casts build a temporary and return a reference to it; GCC 8+ may return null instead
INL=$SDK/epoc32/include/e32cmn.inl
sed -i -E 's/return \(const (TSecureId|TVendorId)&\)iId;/return reinterpret_cast<const \1\&>(iId);/' "$INL"
test "$(grep -c 'reinterpret_cast<const T[SV][a-z]*Id&>(iId)' "$INL")" = 2
# STDCPP programs built with libstdc++ must not get STLport's <exception>
CMN=$SDK/epoc32/include/e32cmn.h
grep -q __SYMBIAN_LIBSTDCXX__ "$CMN" || sed -i 's/^#ifdef __SYMBIAN_STDCPP_SUPPORT__\(.*\)$/#if defined(__SYMBIAN_LIBSTDCXX__)\n\t#include <new>\n\t#include <exception>\n#elif defined(__SYMBIAN_STDCPP_SUPPORT__)\1/' "$CMN"
test "$(grep -c __SYMBIAN_LIBSTDCXX__ "$CMN")" = 1
# The Qt headers are 4.7.2 but the plain link libraries of some modules are 4.6.4
(cd "$SDK/epoc32/release/armv5/lib" && for v in qt*"{00040702}.dso"; do
  n=${v%%\{*}
  for f in $(find . -maxdepth 1 -iname "$n.dso"); do ln -sf "$v" "$f"; done
done)
python3 "$TOP/scripts/qt-names.py" "$SDK/epoc32/include/mw"
if [ ! -x "$TOP/gnupoc-bin/abld" ]; then
  (cd "$TOP/src/gnupoc-package/sdks" && ./install_wrapper "$TOP/gnupoc-bin")
  sed -i "s#^EKA2TOOLS=.*#EKA2TOOLS=$TOP/toolchain/bin#" "$TOP/gnupoc-bin/gnupoc-common.sh"
fi
# the release download has the C++ library ready made; from source, build-libstdcxx.sh adds it
P=$TOP/prebuilt/libstdcxx; I=$SDK/epoc32/include/libstdcxx
if [ -d "$P" ] && [ ! -e "$I" ]; then
  cp -r "$P/include" "$I"
  cp "$P/libstdcxx.lib" "$SDK/epoc32/release/armv5/urel/"
  cp "$P/libstdcxx.lib" "$SDK/epoc32/release/armv5/udeb/" 2>/dev/null || true
fi
cat > "$TOP/env.sh" <<EOF
# source this file:  . $TOP/env.sh
export EPOCROOT=$SDK/
export PATH=$TOP/gnupoc-bin:$TOP/toolchain/bin:\$PATH
EOF
echo "SDK ready: $SDK"
