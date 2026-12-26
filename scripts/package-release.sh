#!/bin/sh
# Packs dist/symbian3-toolchain-linux-VERSION-x86_64.tar.xz: this repository, the built compiler and host
# tools, the C++ library and the two upstream repos that install-sdk.sh needs. Nothing from the Nokia SDK.
# Run it after build-gcc.sh, build-host-tools.sh, install-sdk.sh and build-libstdcxx.sh.
set -e
V=${1:?usage: package-release.sh VERSION}
TOP=$(cd "$(dirname "$0")/.." && pwd); cd "$TOP"; . ./env.sh
N=symbian3-toolchain-linux-$V-x86_64; S=build/package/$N
test -z "$(git status --porcelain)" || { echo "commit your changes first"; exit 1; }
rm -rf build/package; mkdir -p "$S/prebuilt/libstdcxx" "$S/src" dist
git archive HEAD | tar x -C "$S"
cp -a toolchain "$S/"
cp -r build/libstdcxx/inst/include "$S/prebuilt/libstdcxx/include"
cp -r libstdcxx/compat "$S/prebuilt/libstdcxx/include/symbian"
cp build/libstdcxx/pack/libstdcxx.lib "$S/prebuilt/libstdcxx/"
for r in gnupoc-package GCC4Symbian; do
  mkdir "$S/src/$r"; git -C "src/$r" archive HEAD | tar x -C "$S/src/$r"
done
rm -r "$S"/src/gnupoc-package/tools/makesis-*/test   # sample installers, a test key and certificate; not needed
# The compiler finds its files relative to itself, so the build folder in it is only a leftover.
# Same length, or the binaries would break.
python3 - "$S" "$HOME/" <<'PY'
import os, sys
top, home = sys.argv[1], sys.argv[2].encode()
new = b"/opt/" + b"x" * (len(home) - 6) + b"/"
assert len(new) == len(home)
for d, _, names in os.walk(top):
    for n in names:
        p = os.path.join(d, n)
        if os.path.islink(p): continue
        data = open(p, "rb").read()
        if home in data:
            with open(p, "r+b") as f: f.write(data.replace(home, new))
PY
if grep -rqF "$HOME/" "$S"; then echo "build path left in the package"; exit 1; fi
if find "$S" -name '*.pem' -o -name '*.key' -o -name env.sh -o -name epoc32 | grep .; then
  echo "file that must not be published"; exit 1
fi
tar c --owner=0 --group=0 --numeric-owner -C build/package "$N" | xz -T0 -6 > "dist/$N.tar.xz"
(cd dist && sha256sum "$N.tar.xz" > SHA256SUMS.txt)
rm -rf build/package
ls -l "dist/$N.tar.xz"
