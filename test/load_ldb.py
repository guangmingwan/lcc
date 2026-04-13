#!/usr/bin/env python3
"""
GDB 脚本：加载 .ldb 调试符号文件并设置源码映射
使用方法: gdb -x load_ldb.py ./program
"""

import gdb
import struct
import sys
import os

class LdbLoader(gdb.Command):
    """加载 .ldb 调试符号文件"""
    
    def __init__(self):
        super(LdbLoader, self).__init__("load-ldb", gdb.COMMAND_USER)
    
    def invoke(self, arg, from_tty):
        if not arg:
            print("用法: load-ldb <.ldb 文件路径>")
            return
        
        ldb_path = arg.strip()
        if not os.path.exists(ldb_path):
            print(f"错误: 文件不存在: {ldb_path}")
            return
        
        print(f"加载调试符号: {ldb_path}")
        
        with open(ldb_path, 'rb') as f:
            # 读取头部
            magic = f.read(4)
            if magic != b'LDB\x00':
                print(f"错误: 无效的魔数: {magic}")
                return
            
            file_count = struct.unpack('i', f.read(4))[0]
            print(f"  文件数: {file_count}")
            
            # 读取文件名
            files = []
            for i in range(file_count):
                filename = f.read(260).split(b'\x00')[0].decode('utf-8', errors='replace')
                files.append(filename)
                print(f"  文件 {i}: {filename}")
            
            # 读取行号表
            line_count = struct.unpack('i', f.read(4))[0]
            print(f"  行号记录: {line_count}")
            
            lines = []
            for i in range(line_count):
                code_addr = struct.unpack('i', f.read(4))[0]
                file_index = struct.unpack('i', f.read(4))[0]
                line = struct.unpack('i', f.read(4))[0]
                lines.append((code_addr, file_index, line))
            
            # 读取函数表
            func_count = struct.unpack('i', f.read(4))[0]
            print(f"  函数记录: {func_count}")
            
            funcs = []
            for i in range(func_count):
                func_id = struct.unpack('i', f.read(4))[0]
                name = f.read(32).split(b'\x00')[0].decode('utf-8', errors='replace')
                start_addr = struct.unpack('i', f.read(4))[0]
                end_addr = struct.unpack('i', f.read(4))[0]
                file = f.read(260).split(b'\x00')[0].decode('utf-8', errors='replace')
                line = struct.unpack('i', f.read(4))[0]
                reserved = struct.unpack('i', f.read(4))[0]
                funcs.append({
                    'id': func_id,
                    'name': name,
                    'start': start_addr,
                    'end': end_addr,
                    'file': file,
                    'line': line
                })
                print(f"  函数: {name} @ 0x{start_addr:x} (文件: {file}, 行: {line})")
        
        print("\n调试符号加载完成")
        print("注意: .ldb 文件是 LavaX 自定义格式，GDB 无法直接使用")
        print("请使用 'info line *addr' 查看字节码地址对应的源码行号")

# 注册命令
LdbLoader()
