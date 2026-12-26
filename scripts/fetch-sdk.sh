#!/bin/sh
# Symbian^3 SDK v1.0 (Nokia, proprietary EULA) from archive.org, or from the RetroArchive copy if that fails.
set -e
cd "$(dirname "$0")/.."; mkdir -p downloads; cd downloads
F=symbian_3_sdk_v1_0_en.zip
SUM="dc8ef2abb3107b9ef1f5bee8a7fe1bd5609474e8  $F"
ok() { echo "$SUM" | sha1sum -c --status 2>/dev/null; }
# -C - continues a partial file; both copies are the same bytes. Under 10 KB/s for a minute counts as failed.
get() { curl -fL -C - --retry 3 --connect-timeout 20 --speed-limit 10000 --speed-time 60 -o "$F" "$1"; }
ok || get "https://archive.org/download/nokia_sdks_n_dev_tools/$F" || echo "archive.org failed, trying the RetroArchive copy"
ok || get "https://github.com/manojanasuri16/RetroArchive-vault/releases/download/symbian3-sdk-1.0/$F"
echo "$SUM" | sha1sum -c
