#!/bin/bash
cd "$(dirname "$0")/padtrio2" || exit 1
exec >log.txt 2>&1
echo "PAD Continuo R36S 2.0 | R36S"
uname -m
pwd
chmod +x ./trio 2>/dev/null || :
export SDL_AUDIODRIVER=alsa
export SDL_VIDEODRIVER=kmsdrm
./trio
rc=$?
echo "KMSDRM / ALSA = $rc"
if [ "$rc" -ne 0 ]; then
  unset SDL_VIDEODRIVER SDL_AUDIODRIVER
  ./trio
  rc=$?
  echo "SDL automatico = $rc"
fi
exit "$rc"
