#!/usr/bin/env python3
"""
修复 DrawGraphic 函数的脚本
由于 LavaX 编译器不支持地址偏移计算,生成使用 if-else 链的代码
"""

# 读取源文件
with open('games/博士失踪记.c', 'r', encoding='utf-8') as f:
    content = f.read()

# 对象ID定义 (从源文件中提取)
OBJ_DEFS = {
    'OBJ_BLANK': 0,
    'OBJ_TREE': 1,
    'OBJ_BRICK': 2,
    'OBJ_GRAY': 3,
    'OBJ_MAN': 4,
    'OBJ_MAN2': 5,
    'OBJ_GLOBALVIEW1': 6,
    'OBJ_GLOBALVIEW2': 7,
    'OBJ_GLOBALVIEW3': 8,
    'OBJ_GLOBALVIEW4': 9,
    'OBJ_GLOBALVIEW5': 10,
    'OBJ_GLOBALVIEW6': 11,
    'OBJ_GLOBALVIEW7': 12,
    'OBJ_GLOBALVIEW8': 13,
    'OBJ_DR': 14,
    'OBJ_DRHOUSE1': 15,
    'OBJ_DRHOUSE2': 16,
    'OBJ_DRHOUSE3': 17,
    'OBJ_DRHOUSE4': 18,
    'OBJ_DRHOUSE5': 19,
    'OBJ_DRHOUSE6': 20,
    'OBJ_SLEEP': 21,
    'OBJ_OFFICE1': 22,
    'OBJ_OFFICE2': 23,
    'OBJ_SMILE': 24,
    'OBJ_OFFICE3': 25,
    'OBJ_OFFICE4': 26,
    'OBJ_OFFICE5': 27,
    'OBJ_OFFICE6': 28,
    'OBJ_CHEMICAL': 29,
    'OBJ_RICHHOUSE1': 30,
    'OBJ_RICHHOUSE2': 31,
    'OBJ_RICHHOUSE3': 32,
    'OBJ_RICHHOUSE4': 33,
    'OBJ_RICHHOUSE5': 34,
    'OBJ_RICHHOUSE6': 35,
    'OBJ_RICHHOUSE7': 36,
    'OBJ_RICHHOUSE8': 37,
    'OBJ_RICHHOUSE9': 38,
    'OBJ_RAPID1': 40,
    'OBJ_RAPID2': 41,
    'OBJ_RAPID3': 42,
    'OBJ_RAPID4': 43,
    'OBJ_RAPID5': 44,
    'OBJ_RAPID6': 45,
    'OBJ_DOORCLOSE': 46,
    'OBJ_DOOROPEN': 47,
    'OBJ_STAIR1': 48,
    'OBJ_STAIR2': 49,
    'OBJ_FLOWER': 50,
    'OBJ_HOME1': 51,
    'OBJ_HOME2': 52,
    'OBJ_HOME3': 53,
    'OBJ_HOME4': 54,
    'OBJ_TABLE': 55,
    'OBJ_CABINET': 56,
    'OBJ_GIRL': 57,
    'OBJ_BED': 58,
    'OBJ_POLICE': 59,
    'OBJ_SLINGSHOT': 60,
    'OBJ_TICKETMACHINE': 61,
    'OBJ_MONEY': 62,
    'OBJ_TICKET': 63,
    'OBJ_CELLPHONE': 64,
    'OBJ_STREETLAMP': 65,
    'OBJ_INVOICE': 66,
    'OBJ_COMPUTER': 67,
    'OBJ_CC800': 68,
    'OBJ_WATER': 69,
    'OBJ_CABINET_OPEN': 70,
    'OBJ_BADMANL': 71,
    'OBJ_BADMANR': 72,
    'OBJ_RAPIDCAR1': 73,
    'OBJ_RAPIDCAR2': 74,
    'OBJ_RAPIDCAR3': 75,
    'OBJ_TRACK': 76,
    'OBJ_CLOSESTOOL': 77,
    'OBJ_TOILETPAPER': 78,
    'OBJ_SAD': 79,
    'OBJ_ASSISTANT': 80,
}

GRAPHIC_DATA_ADDR = 0x23A2
OBJECT_DATA_SIZE = 40

# 生成新的 DrawGraphic 函数
new_func = '''//----------------------------------------------------------------

void DrawGraphic(int x,int y,int iObjectID)
{
'''

# 生成 if-else 链
first = True
for obj_name, obj_id in sorted(OBJ_DEFS.items(), key=lambda x: x[1]):
    addr = GRAPHIC_DATA_ADDR + obj_id * OBJECT_DATA_SIZE
    if first:
        new_func += f'\tif (iObjectID=={obj_name}) '
        first = False
    else:
        new_func += f'\telse if (iObjectID=={obj_name}) '
    
    # 使用 WriteBlock 直接绘制
    new_func += f'WriteBlock(x*16,y*20,16,20,1,0x{addr:04X});\n'

new_func += '''\telse WriteBlock(x*16,y*20,16,20,1,0x23A2);
}

'''

# 找到并替换 DrawGraphic 函数
import re

# 匹配旧的 DrawGraphic 函数
pattern = r'//[-]+\nvoid DrawGraphic\(int x,int y,int iObjectID\)\s*\{[^}]*\{[^}]*\}[^}]*\}'

# 查找函数位置
match = re.search(pattern, content, re.DOTALL)
if match:
    print(f"找到 DrawGraphic 函数,位置: {match.start()}-{match.end()}")
    # 替换函数
    new_content = content[:match.start()] + new_func + content[match.end():]
    
    # 写入文件
    with open('games/博士失踪记.c', 'w', encoding='utf-8') as f:
        f.write(new_content)
    print("修复完成!")
else:
    print("未找到 DrawGraphic 函数,尝试另一种匹配方式...")
    # 尝试匹配更简单的模式
    pattern2 = r'void DrawGraphic\(int x,int y,int iObjectID\)\s*\{[^}]+\}'
    match2 = re.search(pattern2, content, re.DOTALL)
    if match2:
        print(f"找到 DrawGraphic 函数 (模式2),位置: {match2.start()}-{match2.end()}")
        new_content = content[:match2.start()] + new_func.strip() + content[match2.end():]
        
        with open('games/博士失踪记.c', 'w', encoding='utf-8') as f:
            f.write(new_content)
        print("修复完成!")
    else:
        print("仍未找到函数,手动插入...")
        # 在 DrawMap 函数前插入
        pattern3 = r'void DrawMap\(\)'
        match3 = re.search(pattern3, content)
        if match3:
            insert_pos = match3.start()
            new_content = content[:insert_pos] + new_func + content[insert_pos:]
            with open('games/博士失踪记.c', 'w', encoding='utf-8') as f:
                f.write(new_content)
            print("修复完成!")
        else:
            print("错误: 无法找到插入位置")
