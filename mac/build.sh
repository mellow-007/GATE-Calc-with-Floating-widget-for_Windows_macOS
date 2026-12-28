#!/bin/sh
# Builds a universal (Apple silicon + Intel) app into bin/. Needs: xcode-select --install
set -e
cd "$(dirname "$0")/.."
# Builds the classic calculator, then the 2027 layout.
for V in "" "-2027"; do
DEF=""; [ -n "$V" ] && DEF="-DLAYOUT_2027"
APP="bin/GATE Calculator$V.app/Contents"
mkdir -p "$APP/MacOS" "$APP/Resources"
cp mac/app.icns "$APP/Resources/app.icns"
# llvm_math.h was merged without its ARM-only headers, so on a temporary copy of
# the sources we hide ARM from it and it uses its portable C++ code instead.
rm -rf bin/src && cp -R src bin/src
sed -i.bak 's/^#if defined(__aarch64__) || defined(__arm64__) || defined(_M_ARM64)/#if 0/' bin/src/llvm_math.h
clang++ -std=c++17 -O2 -fobjc-arc -arch arm64 -arch x86_64 -mmacosx-version-min=13.3 $DEF -ffp-contract=off \
  bin/src/engine.cpp bin/src/jsnum.cpp bin/src/ui/controller.cpp mac/main.mm -framework Cocoa -o "$APP/MacOS/GATECalculator"
cat > "$APP/Info.plist" << PLIST
<?xml version="1.0" encoding="UTF-8"?>
<plist version="1.0"><dict>
<key>CFBundleExecutable</key><string>GATECalculator</string>
<key>CFBundleIconFile</key><string>app</string>
<key>CFBundleIdentifier</key><string>io.github.mellow-007.gatecalculator$V</string>
<key>CFBundleName</key><string>GATE Calculator</string>
<key>CFBundlePackageType</key><string>APPL</string>
<key>LSMinimumSystemVersion</key><string>13.3</string>
<key>NSHighResolutionCapable</key><true/>
</dict></plist>
PLIST
codesign --force --sign - "bin/GATE Calculator$V.app"
(cd bin && ditto -c -k --keepParent "GATE Calculator$V.app" GATE-Calculator$V-mac.zip)
echo "Built bin/GATE-Calculator$V-mac.zip"
done
