#!/bin/sh
set -eu
cd "$(dirname "$0")"
app=build/EvE.app
mkdir -p "$app/Contents/MacOS" "$app/Contents/Resources"
cp Info.plist "$app/Contents/Info.plist"
cp EvE.icns "$app/Contents/Resources/EvE.icns"
cp EvE.png "$app/Contents/Resources/EvE.png"
cp Golden.png "$app/Contents/Resources/Golden.png"
clang -arch arm64 -arch x86_64 -mmacosx-version-min=12.0 -fobjc-arc -O2 \
  -framework Cocoa -framework ServiceManagement -framework QuartzCore cat.m -o "$app/Contents/MacOS/EvE"
codesign --force -s - "$app"
codesign --verify --strict --all-architectures "$app"
