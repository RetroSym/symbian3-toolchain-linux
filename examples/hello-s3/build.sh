#!/bin/sh
# Builds hellos3.exe with GCC 12 against the Symbian^3 SDK and packs dist/HelloS3.sis (self-signed).
set -e
cd "$(dirname "$0")"
TOP=$(cd ../.. && pwd); . "$TOP/env.sh"
TOOLS=${TOOLS:-$TOP/../retrosend/tools}      # ensymble + Python 2
R=${EPOCROOT}epoc32; EXE=$R/release/gcce/urel/hellos3.exe
rm -rf build dist; mkdir -p build dist; rm -f "$EXE"
cp -r group src data build/
if ! (cd build/group && bldmake bldfiles && abld build gcce urel) > build/build.log 2>&1 || [ ! -f "$EXE" ]; then
  echo "build failed:"; grep -nE 'error|Error|undefined|\*\*\*' build/build.log | head -40; exit 1
fi
mkdir -p cert
if [ ! -f cert/key.pem ]; then
  openssl req -x509 -newkey rsa:1024 -sha1 -nodes -not_before 20080101000000Z -not_after 20371231000000Z \
    -subj "/CN=HelloS3/O=HelloS3" -keyout cert/key.pem -out cert/cert.pem 2>/dev/null
  openssl rsa -in cert/key.pem -traditional -out cert/key.pem 2>/dev/null
fi
S=build/sis; mkdir -p $S/sys/bin $S/resource/apps $S/private/10003a3f/import/apps
cp "$EXE" $S/sys/bin/
cp "$R/data/z/resource/apps/hellos3.rsc" $S/resource/apps/
cp "$R/data/z/private/10003a3f/import/apps/hellos3_reg.rsc" $S/private/10003a3f/import/apps/
"$TOOLS/mamba/py27/bin/python2" "$TOOLS/ensymble/src/ensymble.py" simplesis --uid=0xE7A3D519 --version=1.0.0 \
  --caption=HelloS3 --vendor=HelloS3 --cert=cert/cert.pem --privkey=cert/key.pem $S dist/HelloS3.sis </dev/null
ls -l "$EXE" dist/HelloS3.sis
