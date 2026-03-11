# LavaX VM (lvm2)

LavaX 虚拟机，用于运行 .lav 格式的 LavaX 程序。

## 编译

```bash
cd lavaVM
./configure
make
```

编译后会生成 `lvm2` 可执行文件。

## 使用方法

```bash
# 打开指定的 .lav 文件
./lvm2 game.lav

# 打开目录（自动查找第一个 .lav 文件）
./lvm2 /path/to/games/

# 不带参数（加载默认 Shell）
./lvm2

# 显示帮助
./lvm2 --help
```

## 键盘控制映射

| 游戏按键 | 键盘按键 |
|---------|---------|
| **方向键** ||
| ↑ | ↑ (Up Arrow) |
| ↓ | ↓ (Down Arrow) |
| ← | ← (Left Arrow) |
| → | → (Right Arrow) |
| **游戏按钮** ||
| A | `L` 或 `Space` |
| B | `K` 或 `Left Ctrl` |
| X | `P` 或 `Left Shift` |
| Y | `O` 或 `Left Alt` |
| **肩键** ||
| L1 | `Tab` 或 `PageUp` |
| R1 | `Backspace` 或 `PageDown` |
| **系统按键** ||
| Select | `5` 或 `Right Ctrl` |
| Start | `6` 或 `Enter` |
| **特殊功能** ||
| 退出当前程序 | `Enter` (单独按下) 或 `ESC` |
| 退出虚拟机 | `Select` + `Start` 同时按下 |
| 切换网格显示 | `R1` + `Select` |
| 切换FPS显示 | `L1` + `Select` |

## 手柄支持

程序支持标准游戏手柄，按键映射会根据手柄类型自动适配（Xbox 布局或标准布局）。

## 显示模式

- **桌面分辨率 > 1024x600**：使用 640x480 窗口模式
- **桌面分辨率 ≤ 1024x600**：使用全屏模式

## 目录结构

```
LavaXOS/
├── System/
│   ├── ShellX.sys    # 默认 Shell 程序
│   └── Config.ini    # 配置文件
└── ...
```

## 许可证

（待补充）
