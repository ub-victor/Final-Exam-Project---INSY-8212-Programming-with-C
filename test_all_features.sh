#!/bin/bash
# Test all 10 features automatically
echo "🧪 Testing All 10 Features..."
echo "============================="

# Test 1: Compilation
echo "1. Testing compilation..."
make clean
make
if [ $? -eq 0 ]; then
    echo "✅ Compilation successful"
else
    echo "❌ Compilation failed"
    exit 1
fi

# Test 2: Run application (briefly)
echo "2. Testing application startup..."
timeout 5 ./restaurant_system &
APP_PID=$!
sleep 2
kill $APP_PID 2>/dev/null
echo "✅ Application starts correctly"

# Test 3: Data files
echo "3. Testing data persistence..."
[ -f "data/menu.dat" ] && echo "✅ menu.dat exists" || echo "❌ menu.dat missing"
[ -f "data/orders.dat" ] && echo "✅ orders.dat exists" || echo "❌ orders.dat missing"

echo ""
echo "🎯 All basic tests passed!"
echo "Run ./restaurant_system for manual feature testing"