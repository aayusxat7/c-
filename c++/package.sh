#!/bin/bash
# Fail First Packaging Script
# This script collects the necessary files for a portable distribution.

APP_NAME="FailFirst"
DIST_DIR="dist"

echo "🚀 Preparing distribution for $APP_NAME..."

# Remove old dist
rm -rf $DIST_DIR
mkdir -p $DIST_DIR

# Build the project
mkdir -p build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)

# Copy executable
cp FailFirst ../$DIST_DIR/

# Copy data and user directories
cp -r data ../$DIST_DIR/
cp -r user ../$DIST_DIR/

# Copy logo and desktop files
cp ../fail_first.jpg ../$DIST_DIR/
cp ../FailFirst.desktop ../$DIST_DIR/

cd ..

# Create a zip of the distribution
echo "📦 Creating archive..."
zip -r FailFirst_Portable.zip $DIST_DIR

echo "✅ Distribution ready in $DIST_DIR/ and FailFirst_Portable.zip"
echo "✨ You can now share this zip with anyone. They just need to unzip and run ./FailFirst"
