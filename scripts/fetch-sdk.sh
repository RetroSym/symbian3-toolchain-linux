#!/bin/sh
# Symbian^3 SDK v1.0 (Nokia, proprietary EULA: do not redistribute) from archive.org.
set -e
cd "$(dirname "$0")/.."; mkdir -p downloads; cd downloads
F=symbian_3_sdk_v1_0_en.zip
SUM="dc8ef2abb3107b9ef1f5bee8a7fe1bd5609474e8  $F"
echo "$SUM" | sha1sum -c --status 2>/dev/null ||
  curl -fL -C - --retry 5 -o "$F" "https://archive.org/download/nokia_sdks_n_dev_tools/$F"
echo "$SUM" | sha1sum -c
