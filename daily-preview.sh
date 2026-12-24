set -e
clang -O2 -fobjc-arc -framework Cocoa daily-preview.m -o build/preview
build/preview | ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 224x240 -framerate 24 -i - -filter_complex 'color=c=0x292638:s=224x240:r=24[bg];[bg][0:v]overlay=shortest=1:format=rgb:alpha=premultiplied,split[a][b];[a]palettegen[p];[b][p]paletteuse=dither=none' -loop 0 daily.gif
ffmpeg -loglevel error -y -i daily.gif -vf "select='eq(n,7)+eq(n,40)+eq(n,44)+eq(n,78)+eq(n,94)+eq(n,106)+eq(n,132)+eq(n,178)',tile=4x2" -frames:v 1 build/poses.png
