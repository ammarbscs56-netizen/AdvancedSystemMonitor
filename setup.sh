
#!/bin/bash

set -e

echo "Installing Advanced System Monitor dependencies..."

sudo apt update

sudo apt install -y \
    build-essential \
    cmake \
    ninja-build \
    git \
    pkg-config \
    qt6-base-dev \
    qt6-charts-dev \
    gdb

echo "Checking installed dependencies..."

g++ --version
cmake --version
ninja --version
pkg-config --modversion Qt6Widgets
pkg-config --modversion Qt6Charts

echo "All project dependencies installed successfully!"
