#!/bin/bash
echo "🍽️ Restaurant System Build Script"
echo "================================"

# Check dependencies
if ! command -v gcc &> /dev/null; then
    echo "ERROR: gcc not found. Please install: sudo apt install gcc"
    exit 1
fi

if ! pkg-config --exists gtk+-3.0; then
    echo "ERROR: GTK+3 not found. Please install: sudo apt install libgtk-3-dev"
    exit 1
fi

# Create data directory
mkdir -p data

# Compile
echo "Compiling source files..."
gcc -std=c11 `pkg-config --cflags gtk+-3.0` \
    src/main.c src/menu.c src/order.c \
    src/billing.c src/callbacks.c \
    `pkg-config --libs gtk+-3.0` \
    -o restaurant_system

if [ $? -eq 0 ]; then
    echo "✅ Build successful!"
    echo "Run ./restaurant_system to start the application"
else
    echo "❌ Build failed!"
    exit 1
fi
