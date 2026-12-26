#!/bin/sh
# Builds the phone tests (standard library, DLL, OpenGL ES 2, Qt) and packs dist/S3Tests.sis.
# ONLY="s3gl s3qt" builds just those parts and skips packing.
set -e
cd "$(dirname "$0")"
TOP=$(cd ../.. && pwd); . "$TOP/env.sh"
TOOLS=${TOOLS:-$TOP/../retrosend/tools}      # ensymble + Python 2
MOC=${MOC:-$TOP/../qt4-host/inst/bin/moc}    # moc of Qt 4.7
R=${EPOCROOT:?}epoc32; O=$R/release/gcce/urel; ALL="s3dll s3test s3gl s3qt"
rm -rf ./build; mkdir -p build/moc dist
cp -r group src inc data qtmain build/
"$MOC" inc/s3qt.h -o build/moc/moc_s3qt.cpp
sed -i 's#"[^"]*s3qt\.h"#"s3qt.h"#' build/moc/moc_s3qt.cpp
cd build/group; bldmake bldfiles > ../build.log 2>&1
for p in ${ONLY:-$ALL}; do
  rm -f "${O:?}/${p:?}.exe" "${O:?}/${p:?}.dll"
  abld build gcce urel "$p" >> ../build.log 2>&1 || true
  if [ ! -f "$O/$p.exe" ] && [ ! -f "$O/$p.dll" ]; then
    echo "$p failed:"; grep -nE 'error|Error|undefined|\*\*\*' ../build.log | head -30; exit 1
  fi
  ls -l "$O/$p".[ed][xl][el]
done
cd ../..
[ -z "$ONLY" ] || exit 0
C=$TOP/examples/hello-s3/cert               # made by examples/hello-s3/build.sh
S=build/sis; mkdir -p $S/sys/bin $S/resource/apps $S/private/10003a3f/import/apps
cp "$O/s3dll.dll" "$O/s3test.exe" "$O/s3gl.exe" "$O/s3qt.exe" $S/sys/bin/
cp "$R/data/z/resource/apps/s3test.rsc" "$R/data/z/resource/apps/s3qt.rsc" $S/resource/apps/
cp "$R"/data/z/private/10003a3f/import/apps/s3test_reg.rsc "$R"/data/z/private/10003a3f/import/apps/s3qt_reg.rsc $S/private/10003a3f/import/apps/
"$TOOLS/mamba/py27/bin/python2" "$TOOLS/ensymble/src/ensymble.py" simplesis --uid=0xE7A3D51C --version=1.0.0 \
  --caption="S3 tests" --vendor=S3Tests --cert="$C/cert.pem" --privkey="$C/key.pem" $S dist/S3Tests.sis </dev/null
ls -l dist/S3Tests.sis
