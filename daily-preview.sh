#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
clang -O2 -fobjc-arc -framework Cocoa daily-preview.m -o build/preview
i=0
for name in 01-rub 02-tail 03-peek 05-sleep 06-carry 07-land 08-wake; do
 build/preview "$i" | ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 224x240 -framerate 30 -i - -filter_complex 'color=c=0x292638:s=224x240:r=30[bg];[bg][0:v]overlay=shortest=1:format=rgb:alpha=premultiplied,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none' -loop 0 "build/v11-$name.gif"
 i=$((i+1))
done
