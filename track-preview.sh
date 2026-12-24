set -eu
cd "$(dirname "$0")"
mkdir -p build
clang -O2 -fobjc-arc -framework Cocoa track-preview.m -o build/track
build/track | ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 560x428 -framerate 30 -i - -filter_complex 'color=c=0x292638:s=560x428:r=30[bg];[bg][0:v]overlay=shortest=1:format=rgb:alpha=premultiplied,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none' -loop 0 build/pointer.gif
