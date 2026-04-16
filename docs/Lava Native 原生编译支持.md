# LavaX 原生编译支持

## 概述

LavaX 现在支持通过引入 `lava_rt_bridge.h` 文件，使用 gcc 直接编译 LavaX 代码为原生可执行文件，无需通过虚拟机运行。

## 实现原理

1. **创建 `lava_rt_bridge.h` 兼容头文件**
   - 提供与 LavaX 语法兼容的类型定义
   - 封装运行时库的图形 API 函数
   - 提供指针操作宏，模拟 LavaX 的指针语法
   - 兼容 LavaX 的特殊指令

2. **编译运行时库**
   - 生成 `liblava-rt.a` 静态库
   - 包含图形 API 和运行时支持

3. **使用 gcc 编译**
   - 引入 `lava_rt_bridge.h`
   - 链接 `liblava-rt.a` 库
   - 编译为原生可执行文件

## 使用方法

### 1. 引入头文件

在 LavaX 代码中添加：

```c
#include "lavaRuntime/lava_rt_bridge.h"
```

### 2. 编译命令

使用 gcc 编译：

```bash
gcc source.c -o output -Ipath/to/lavaRuntime -Lpath/to -llava-rt
```

### 3. 运行

直接运行生成的可执行文件：

```bash
./output
```

## 特点

- **保持 LavaX 语法**：代码可以使用 LavaX 的语法特性
- **跨平台兼容**：支持 Linux、Windows 和 macOS
- **无需虚拟机**：直接编译为原生可执行文件，运行速度更快
- **与字节码模式兼容**：同一代码可以同时支持字节码模式和原生模式

## 测试验证

测试程序 `test/test_native_full.c` 已经成功验证了原生编译功能：

1. **编译成功**：使用 gcc 编译为原生可执行文件
2. **运行成功**：程序正常执行并返回预期结果
3. **功能完整**：支持基本算术运算、位运算、比较运算、逻辑运算、条件语句和循环

## 支持的 LavaX 特性

### 数据类型
- `char`：8 位无符号整数 (0-255)
- `int`：16 位有符号整数 (-32768~32767)
- `long`：32 位有符号整数
- `float`：32 位 IEEE 浮点数
- `addr`：32 位内存地址

### 图形 API
- `SetScreen`：设置屏幕模式
- `ClearScreen`：清屏
- `Refresh`：刷新屏幕
- `Point`：画点
- `Line`：画线
- `Box`：画矩形
- `Circle`：画圆
- `Ellipse`：画椭圆
- `Block`：画填充块
- `TextOut`：文本输出
- `WriteBlock`：写入图形块
- `GetBlock`：获取图形块
- `SetGraphMode`：设置图形模式
- `SetFgColor`：设置前景色
- `SetBgColor`：设置背景色
- `SetPalette`：设置调色板
- `Fade`：淡入淡出

### 指针操作
- `PTR(type, addr)`：指针解引用
- `IPTR(type, addr)`：整数指针解引用
- `LPTR(type, addr)`：长指针解引用

### 特殊指令
- `#width`：屏幕宽度
- `#height`：屏幕高度
- `#color`：颜色模式
- `#pen`：画笔设置
- `#autoscreen`：自动屏幕管理
- `#watch`：监视模式
- `#secret`：保密模式
- `#loadall`：加载所有资源
- `#bigram`：双字节模式
- `#encoding`：编码设置

## 限制

- 部分 LavaX 特有指令可能需要额外实现
- 某些平台特定功能可能需要适配
- 性能优化可能需要针对不同平台进行调整

## 示例

### 基本示例

```c
#include "lavaRuntime/lava_rt_bridge.h"

int main() {
    int a = 10;
    int b = 3;
    int result = a + b;
    return result;
}
```

### 图形示例

```c
#include "lavaRuntime/lava_rt_bridge.h"

int main() {
    SetScreen(2); // 16色模式
    ClearScreen();
    SetFgColor(15); // 白色
    TextOut(10, 10, "Hello LavaX", 1);
    Refresh();
    return 0;
}
```

## 未来计划

1. **完善图形系统**：增强图形 API 支持
2. **优化性能**：针对不同平台进行性能优化
3. **扩展功能**：支持更多 LavaX 特性
4. **文档完善**：提供更详细的使用指南

## 结论

LavaX 原生编译支持为开发者提供了一种新的选择，既可以使用虚拟机运行字节码，也可以编译为原生可执行文件，提高运行速度。这种双模式支持使得 LavaX 更加灵活，适应不同的应用场景。