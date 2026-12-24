#!/bin/sh
set -eu
cd "$(dirname "$0")"
sh build.sh
clang -O2 -fobjc-arc -framework Cocoa verify.m -o verify
./verify
python3 tests.py
ditto build/EvE.app Test.app
clang -O2 -fobjc-arc -framework Cocoa -framework ServiceManagement -framework QuartzCore test.m -o Test.app/Contents/MacOS/EvE
codesign --force -s - Test.app
Test.app/Contents/MacOS/EvE
