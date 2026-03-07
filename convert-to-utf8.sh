#!/bin/bash
#
# convert-to-utf8.sh - 将源代码文件转换为 UTF-8 编码
# 
# 使用方法:
#   ./convert-to-utf8.sh [源目录] [目标目录]
#
# 示例:
#   ./convert-to-utf8.sh "/c/Users/Administrator/Downloads/Lc-new" "."
#

set -e

SRC_DIR="${1:-/c/Users/Administrator/Downloads/Lc-new}"
DST_DIR="${2:-.}"

echo "========================================"
echo "  源代码 UTF-8 编码转换脚本"
echo "========================================"
echo ""
echo "源目录：$SRC_DIR"
echo "目标目录：$DST_DIR"
echo ""

# 需要转换的文件列表
FILES="cmain.c cpre.c clex.c cexp.c cdecl.c cerror.c comm.h code.h"

for file in $FILES; do
    echo "转换：$file ..."
    if [ -f "$SRC_DIR/$file" ]; then
        # 使用 PowerShell 转换编码
        powershell -Command "Get-Content '$SRC_DIR/$file' -Encoding Default | Out-File -Encoding UTF8 '$DST_DIR/$file'"
        echo "  ✓ $file 转换完成"
    else
        echo "  ✗ 文件不存在：$SRC_DIR/$file"
    fi
done

echo ""
echo "========================================"
echo "  转换完成！"
echo "========================================"
