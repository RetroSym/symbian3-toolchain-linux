#!/bin/sh
# Native SDK tools (elf2e32, rcomp, bmconv, uidcrc, mifconv, ...) from GnuPoc source.
set -e
TOP=$(cd "$(dirname "$0")/.." && pwd)
T=$TOP/build/host-tools; OUT=$TOP/toolchain/bin; W=$TOP/build/compat-bin
mkdir -p "$OUT" "$W"
[ -d "$T" ] || cp -r "$TOP/src/gnupoc-package/tools" "$T"
# ~2010 code: compile it with the language standards of its time
printf '#!/bin/sh\nexec /usr/bin/g++ -std=gnu++98 -fpermissive -w -fcommon "$@"\n' > "$W/g++"
printf '#!/bin/sh\nexec /usr/bin/gcc -std=gnu89 -w -fcommon -Wno-error=implicit-function-declaration -Wno-error=int-conversion -Wno-error=incompatible-pointer-types "$@"\n' > "$W/gcc"
cp "$W/g++" "$W/c++"; cp "$W/gcc" "$W/cc"; chmod +x "$W"/*
PATH=$W:$PATH; export PATH
# "pointer > 0" is a hard error in current GCC
sed -i 's/(foundPath > 0)/(foundPath != 0)/' "$T/bmconv-1.1.0-2/src/pbmcomp.cpp"
(cd "$T/petran-1.1.0" && make && cp e32uid/uidcrc "$OUT")
(cd "$T/bmconv-1.1.0-2" && make && cp src/bmconv "$OUT")
(cd "$T/rcomp-7.0.1" && make && cp src/rcomp "$OUT")
grep -q "elf2e32: Error" "$T/elf2e32/reloc.cpp" || patch -d "$T" -p1 < "$TOP/scripts/patches/elf2e32-undefined.patch"
(cd "$T/elf2e32" && make -f Makefile.local-libelf libelf.a all &&
  cp elf2e32 elftran gendirective genstubs getexports "$OUT")
g++ "$T/mifconv.cpp" -o "$OUT/mifconv"
ln -sf /usr/bin/make "$OUT/extmake"
ln -sf /usr/bin/true "$OUT/rem"
cp "$T/del" "$T/copy" "$OUT"
# makesis/signsis need OpenSSL 1.0, so they are not built; package with ensymble.
for t in uidcrc bmconv rcomp elf2e32 elftran genstubs getexports mifconv; do test -x "$OUT/$t"; done
echo "host tools OK: $OUT"
