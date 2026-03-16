# LVM 解释器调试指南

## 命令行选项

| 选项 | 说明 |
|------|------|
| `-g, --gui` | 启用图形模式 (SDL) |
| `-d, --debug` | 启用调试模式 + 单步执行 |
| `-v, --verbose` | 启用详细调试信息 (不单步) |
| `-s, --step` | 启用单步执行模式 |

## 使用示例

### 1. 基本运行
```bash
./lvm test.lav
```

### 2. 图形模式运行
```bash
./lvm -g test.lav
```

### 3. 调试模式 (单步执行)
```bash
./lvm -d test.lav
```
按 Enter 单步执行，q 退出，c 继续运行

### 4. 详细调试信息 (推荐用于问题诊断)
```bash
./lvm -v test.lav
```

### 5. 图形模式 + 详细调试
```bash
./lvm -v -g test.lav
```

## 调试信息说明

### 启动信息
```
LAV 解释器：已加载 'test.lav'
  代码大小：623 字节
  代码起始：0x0010
  入口地址：0x0017
  RamBits: 16
开始执行...
[DEBUG] 调试模式已启用，将显示详细调试信息
[DEBUG] 数据段大小: 65536, 局部变量: 16384, 栈大小: 65536
```

### 图形操作调试
```
[ClearScreen] 清除屏幕
[Block] 实心矩形: (10,10)-(50,40), type=1, 大小=41x31
[Rectangle] 空心矩形: (60,10)-(100,40), type=1
[Line] (10,50)-(150,50), color=1
[Circle] 中心(40,80), 半径=20, color=1
[Point] (120,60), color=1
[TextOut] 坐标(10,120), 文本="LavaX Test", mode=0x81
[Refresh] 刷新屏幕显示
```

### WriteBlock 详细调试
```
[WriteBlock] x=60, y=30, w=11, h=16, type=0x01, addr=0x2000
  data_offset=0x0, data_size=65536, local_vars_size=16384
  data[0:8] = FF E0 80 20 BB A0 8A 20
[WriteBlock] 开始绘制: data_offset=0x0, size=11x16, mode=1, invert=0
[WriteBlock] 行0: 0xFFE0 -> 二进制: 111111111110
[WriteBlock] 行1: 0x8020 -> 二进制: 100000000010
[WriteBlock] 行2: 0xBBA0 -> 二进制: 101110111010
[WriteBlock] 行3: 0x8A20 -> 二进制: 100010100010
[WriteBlock] 完成: 共绘制 93 个像素
```

### 性能信息
```
执行结束，共执行 25 条指令
[DEBUG] 执行时间: 0.001 秒, 速度: 25000 指令/秒
[DEBUG] 最终栈状态: SP=8209, BP=8192
```

### printf 调试
```
[printf] 调用前栈状态: SP=8211
  stack[SP-2]=29 (0x1d)
  stack[SP-1]=1 (0x1)
  stack[SP+0]=0 (0x0)
  stack[SP+1]=0 (0x0)
[printf] fmt_addr=0x1d, param_count=1, extra_params=0
[printf] 调用后栈状态: SP=8209
```

### 系统调用调试
```
[TK_CALL] 系统调用: func_id=1 (0x1), SP=8211
  [TK_ADDBP] operand=7, space_needed=16, SP: 8192 -> 8208
```

## 常见问题诊断

### 1. WriteBlock 不显示图像
检查调试输出：
- 确认 `data[0:8]` 显示正确的字体数据
- 确认 `data_offset` 计算正确（虚拟地址 0x2000 应映射到 0x0）
- 确认 `pixels_drawn` 数量 > 0

### 2. 图形窗口不显示
- 确保使用 `-g` 参数
- 检查 `[DEBUG] GUI模式已启用` 输出
- 检查 SDL 错误信息

### 3. 性能问题
查看性能信息：
- 执行时间
- 指令执行速度
- 如果速度过慢，可能存在无限循环

### 4. 内存访问错误
查看警告信息：
```
警告：data_read 越界访问 addr=12345 (offset=10345, size=65536)
警告：栈下溢!
警告：栈溢出!
```

## 注意事项

1. `-v` 模式会产生大量调试输出，建议重定向到文件：
   ```bash
   ./lvm -v test.lav 2>&1 | tee debug.log
   ```

2. 图形模式需要 SDL 支持，使用 `-v -g` 可以同时看到图形和调试信息

3. 调试信息不会影响程序执行逻辑，可以安全地保留在代码中

4. 所有调试信息都输出到 stderr，正常输出到 stdout

## 调试技巧

1. 使用 `grep` 过滤特定调试信息：
   ```bash
   ./lvm -v test.lav 2>&1 | grep "\[Block\]\|\[WriteBlock\]"
   ```

2. 对比不同测试文件的执行：
   ```bash
   ./lvm -v test1.lav > debug1.log 2>&1
   ./lvm -v test2.lav > debug2.log 2>&1
   diff debug1.log debug2.log
   ```

3. 使用单步模式逐步分析问题：
   ```bash
   ./lvm -d test.lav
   ```

4. 查看特定地址的内存访问：
   ```bash
   ./lvm -v test.lav 2>&1 | grep "addr=0x2000"
   ```
