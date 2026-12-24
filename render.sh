set -e
clang -O2 -fobjc-arc -framework Cocoa preview.m -o preview
./preview | ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 880x520 -framerate 25 -i - -filter_complex 'color=c=0x292638:s=880x520:r=25[bg];[bg][0:v]overlay=shortest=1:format=rgb:alpha=premultiplied,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none' -loop 0 party.gif
ffmpeg -loglevel error -y -i party.gif -vf "select='eq(n,12)+eq(n,24)+eq(n,65)+eq(n,97)+eq(n,111)+eq(n,121)+eq(n,135)+eq(n,186)',scale=440:260,tile=2x4" -frames:v 1 check.png
