#!/bin/bash
# VSCode LavaX Native GDB 调试快速测试脚本

echo "=========================================="
echo " LavaX Native GDB 源码级调试 - VSCode 测试"
echo "=========================================="
echo ""

# 检查编译器
if [ ! -f "./lc" ]; then
    echo "❌ 错误: 找不到编译器 ./lc"
    echo "请先运行: make lc"
    exit 1
fi

echo "✅ 编译器存在: ./lc"
echo ""

# 测试文件
TEST_FILE="${1:-test/test_hello.c}"

if [ ! -f "$TEST_FILE" ]; then
    echo "❌ 错误: 测试文件不存在: $TEST_FILE"
    exit 1
fi

echo "📝 测试文件: $TEST_FILE"
echo ""

# 编译
echo "🔨 编译中..."
./lc "$TEST_FILE" -native -o /tmp/lavax_native_test -g 2>&1 | tail -5

if [ $? -ne 0 ]; then
    echo "❌ 编译失败"
    exit 1
fi

echo ""
echo "✅ 编译成功: /tmp/lavax_native_test"
echo ""

# 运行测试
echo "🚀 运行程序..."
/tmp/lavax_native_test
echo ""

# GDB 测试
echo "=========================================="
echo " GDB 源码级调试测试"
echo "=========================================="
echo ""

gdb -nx -batch \
    -ex "echo === 断点在 main 函数 ===\n" \
    -ex "break L_29" \
    -ex "run" \
    -ex "echo === 显示源码 ===\n" \
    -ex "list" \
    -ex "echo === 单步执行 ===\n" \
    -ex "stepi" \
    -ex "stepi" \
    -ex "echo === 当前行 ===\n" \
    -ex "info line" \
    -ex "echo === 继续执行 ===\n" \
    -ex "continue" \
    /tmp/lavax_native_test 2>&1 | grep -v "Thread debugging\|libthread_db\|debuginfod\|Enable debuginfod"

echo ""
echo "=========================================="
echo " 测试完成"
echo "=========================================="
echo ""
echo "💡 VSCode 调试提示:"
echo "   1. 按 F5 启动调试"
echo "   2. 选择 '🔥 LavaX Native GDB 源码级调试'"
echo "   3. 自动断点在 main 函数"
echo "   4. 可以查看源码、单步执行"
echo ""
