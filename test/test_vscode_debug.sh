#!/bin/bash
# VSCode LavaX Native GDB 调试快速测试脚本 (新版: 使用 lava_rt_native.h)

echo "=========================================="
echo " LavaX Native GDB 源码级调试 - VSCode 测试"
echo "=========================================="
echo ""

# 检查运行时库
if [ ! -f "./liblava-rt.a" ]; then
    echo "❌ 错误: 找不到运行时库 ./liblava-rt.a"
    echo "请先运行: make lava-rt"
    exit 1
fi

echo "✅ 运行时库存在: ./liblava-rt.a"
echo ""

# 测试文件
TEST_FILE="${1:-test/test_hello.c}"

if [ ! -f "$TEST_FILE" ]; then
    echo "❌ 错误: 测试文件不存在: $TEST_FILE"
    exit 1
fi

# 创建包含兼容头文件的临时源码
TMP_SRC="/tmp/lavax_native_tmp.c"
echo "#define LAVA_NATIVE_COMPILED 1" > "$TMP_SRC"
echo "#include \"common/lava_rt_native.h\"" >> "$TMP_SRC"
cat "$TEST_FILE" >> "$TMP_SRC"

echo "📝 测试文件: $TEST_FILE"
echo ""

# 编译
echo "🔨 编译中 (使用 GCC)..."
gcc "$TMP_SRC" -o /tmp/lavax_native_test -g -I. -L. -llava-rt $(pkg-config --libs sdl2)

if [ $? -ne 0 ]; then
    echo "❌ 编译失败"
    exit 1
fi

echo ""
echo "✅ 编译成功: /tmp/lavax_native_test"
echo ""

# 运行测试
echo "🚀 运行程序..."
/tmp/lavax_native_test &
SLEEP_PID=$!
sleep 2
kill $SLEEP_PID 2>/dev/null

echo ""
echo "=========================================="
echo " GDB 源码级调试测试"
echo "=========================================="
echo ""

# 注意：原生编译后，行号对应的是 TMP_SRC
gdb -nx -batch \
    -ex "echo === 断点在 main 函数 ===\n" \
    -ex "break main" \
    -ex "run" \
    -ex "echo === 显示源码 ===\n" \
    -ex "list" \
    -ex "echo === 单步执行 ===\n" \
    -ex "next" \
    -ex "echo === 继续执行 ===\n" \
    -ex "continue" \
    /tmp/lavax_native_test 2>&1 | grep -v "Thread debugging\|libthread_db\|debuginfod\|Enable debuginfod"

echo ""
echo "=========================================="
echo " 测试完成"
echo "=========================================="
echo ""
echo "💡 VSCode 调试提示:"
echo "   1. 在源码中包含 #include \"common/lava_rt_native.h\""
echo "   2. 使用 GCC 编译带 -g 参数"
echo "   3. 按 F5 启动调试"
echo ""
