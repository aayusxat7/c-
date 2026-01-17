#!/bin/bash
# Fail First - Official Installation Script
# This script builds and integrates Fail First into your Linux system.

set -e # Exit on error

echo "🚀 Starting Fail First Installation..."

APP_NAME="FailFirst"
INSTALL_DIR="/opt/FailFirst"
BIN_LINK="/usr/local/bin/FailFirst"

# 1. Check for basic dependencies
echo "🔍 Checking dependencies..."
for cmd in cmake make g++ zip; do
    if ! command -v $cmd &> /dev/null; then
        echo "❌ Error: $cmd is not installed. Please install it first."
        exit 1
    fi
done

# 2. Build the project
echo "🏗️  Building Fail First..."
mkdir -p build
cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j$(nproc)
cd ..

# 3. Create install directory (requires sudo)
echo "📂 Setting up system directory ($INSTALL_DIR)..."
sudo rm -rf $INSTALL_DIR
sudo mkdir -p $INSTALL_DIR

# 4. Copy application files
echo "📦 Copying assets..."
sudo cp build/FailFirst $INSTALL_DIR/
sudo cp -r data $INSTALL_DIR/
sudo cp -r user $INSTALL_DIR/
sudo cp fail_first.jpg $INSTALL_DIR/
sudo cp FailFirst.desktop $INSTALL_DIR/

# 5. Set permissions
echo "🔐 Setting permissions..."
sudo chmod +x $INSTALL_DIR/FailFirst
# Ensure the user has write access to their own progress in /opt
sudo chmod -R 777 $INSTALL_DIR/user

# 6. Create binary symlink
echo "🔗 Creating system link..."
sudo ln -sf $INSTALL_DIR/FailFirst $BIN_LINK

# 7. Setup Desktop Integration
echo "🖥️  Integrating with Desktop Environment..."
# Update the Icon and Exec paths in the .desktop file for system use
sed -i "s|Exec=FailFirst|Exec=$INSTALL_DIR/FailFirst|g" FailFirst.desktop
sed -i "s|Icon=fail-first|Icon=$INSTALL_DIR/fail_first.jpg|g" FailFirst.desktop

# Install the updated desktop file
sudo cp FailFirst.desktop /usr/share/applications/
sudo update-desktop-database /usr/share/applications/ || true

echo ""
echo "✅ Fail First has been installed successfully!"
echo "🚀 You can now run it by typing 'FailFirst' in your terminal"
echo "🎨 Or find it in your application menu with the logo!"
echo ""
echo "Happy Debugging! 🍞✨"
