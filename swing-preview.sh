#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p build
clang -O2 -fobjc-arc -framework Cocoa swing-preview.m -o build/swing-preview
build/swing-preview | ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 660x334 -framerate 30 -i - -filter_complex 'split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none' -loop 0 daily.gif
