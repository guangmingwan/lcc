#!/usr/bin/env python3
"""
将 GraphicData 从 int 数组转换为 char 数组
"""

import re
import sys

# 读取源文件
with open('/workspace/games/博士失踪记.c', 'r', encoding='utf-8') as f:
    content = f.read()

# 找到 GraphicData 数组定义
pattern = r'(char GraphicData\[\]\[40\]=\{)(.*?)(\};)'
match = re.search(pattern, content, re.DOTALL)

if not match:
    print("未找到 GraphicData 数组")
    sys.exit(1)

prefix = match.group(1)
data = match.group(2)
suffix = match.group(3)

# 处理数据
lines = data.strip().split('\n')
new_lines = []

for line in lines:
    line = line.strip()
    
    # 跳过注释和空行
    if line.startswith('//') or not line:
        new_lines.append(line)
        continue
    
    # 移除末尾的逗号
    if line.endswith(','):
        line = line[:-1]
    
    # 解析 16 进制值
    values = re.findall(r'0x[0-9A-Fa-f]+', line)
    
    # 将每个 int (2 字节，小端) 转换为 2 个 char
    new_values = []
    for val_str in values:
        val = int(val_str, 16)
        # 转换为小端字节序 (低字节在前)
        byte1 = val & 0xFF
        byte2 = (val >> 8) & 0xFF
        new_values.append(f'0x{byte1:02X}')
        new_values.append(f'0x{byte2:02X}')
    
    new_lines.append(','.join(new_values) + ',')

# 重新组装
new_content = prefix + '\n'.join(new_lines) + suffix

# 替换原数组
content = content[:match.start()] + new_content + content[match.end():]

# 写回文件
with open('/workspace/games/博士失踪记.c', 'w', encoding='utf-8') as f:
    f.write(content)

print("转换完成！")
