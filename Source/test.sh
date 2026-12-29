set -eu
for opt in -Os -O2; do
 gcc "$opt" -ffreestanding -mno-red-zone -maccumulate-outgoing-args -mabi=ms -fshort-wchar -ffunction-sections -Wl,--gc-sections mock.c -o check-local
 ./check-local
 echo "$opt passed"
done
