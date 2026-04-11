# Lava Native 原生编译支持改造计划

## 一、改造背景

当前LAVA语言已搭建完整的字节码运行生态：基于**类C89精简语法**设计，搭配自研**LC（Lava Compiler）**编译器、**LVM（Lava Virtual Machine）**虚拟机，内置100+API、图形API及点阵字库，图形底层依托SDL2实现渲染；编译器支持`-g`调试参数，可生成源码与字节码地址映射，虚拟机运行异常时能打印源码级函数栈回溯，基础开发与调试能力完善。

现有模式仅支持**源码→自定义字节码→LVM解释执行**，纯运算、控制指令执行效率受限，图形功能绑定虚拟机运行。为提升程序执行性能，拓展LAVA语言应用场景，实现脱离虚拟机的原生运行，本次改造新增**原生机器码编译支持**，让LAVA源码可直接编译为目标平台原生可执行文件，同时保留原有字节码运行模式、图形能力与调试特性。

## 二、改造目标

1. 为LC编译器新增`-native`编译参数，支持将LAVA源码直接编译为目标平台（x86/ARM优先）原生机器码可执行文件，保留默认字节码编译模式，实现双模式兼容。

2. 打造**Lava Runtime共用运行时库**，抽离LVM中核心逻辑，实现字节码模式与原生模式共用一套API、图形渲染、点阵字库逻辑，保证双模式行为完全一致。

3. 原生模式完整保留SDL2图形能力、100+内置API、点阵字库功能，无代码兼容成本，LAVA源码无需修改即可在双模式下运行。

4. 兼容`-g`调试参数，原生编译生成标准DWARF调试信息，支持GDB直接调试LAVA源码，保留异常栈回溯、源码定位能力。

5. 最小化改造工作量，复用现有编译器前端、LVM核心逻辑与SDL2图形代码，不重构现有架构，降低改造风险。

## 三、现有架构与改造后架构对比

### （一）现有架构（字节码模式）

```Plain Text

LAVA源码（.lava/.c）→ LC编译器 → 自定义字节码 → LVM虚拟机 → 调用内置SDL2图形/API → 程序运行
```

**核心痛点**：依赖LVM解释执行，性能有损耗；图形逻辑与虚拟机强耦合，无法独立运行；调试仅能在虚拟机终端展示，无法兼容标准调试工具。

### （二）改造后架构（双模式兼容）

```Plain Text

┌─────────────────────────────────────────────────────────────────────┐
│                          LAVA源码（.lava/.c）                        │
└───────────────────────────┬─────────────────────────────────────────┘
                            ↓
          ┌─────────────────┴────────────────┬───────────────────────┐
          ↓                                   ↓
【默认字节码模式】                      【-native原生编译模式】
LC编译生成自定义字节码               LC编译生成目标平台汇编代码
          ↓                                   ↓
LVM虚拟机解释执行                  系统汇编器（as）生成目标文件（.o）
          ↓                                   ↓
调用Lava Runtime共用库        链接器（ld）链接Runtime+SDL2+系统库
          ↓                                   ↓
程序运行                          生成原生可执行文件，直接运行
```

**核心优化**：双模式共用Lava Runtime，原生模式无虚拟机开销，性能提升；图形、API逻辑解耦，原生程序独立运行；兼容GDB标准调试。

## 四、核心改造内容

### （一）LC编译器改造：新增-native编译模式

1. **前端逻辑复用**：复用现有词法分析、语法分析、语义检查、AST生成逻辑，无需修改LAVA语法规则，保证源码兼容性。

2. **新增原生代码生成模块**

    - 针对x86/ARM平台，实现AST到平台汇编代码的翻译逻辑，优先完成运算、控制流、函数调用等核心指令的汇编生成。

    - 建立**LAVA内置函数→Lava Runtime C函数**映射表，将图形API、标准API直接转换为Runtime函数调用指令。

3. **调试信息适配**：`-native -g`组合模式下，将原有源码-地址映射表转换为DWARF标准调试信息，嵌入ELF可执行文件，兼容GDB调试。

4. **编译流程控制**：新增编译模式判断逻辑，默认生成字节码，携带`-native`参数时切换为原生汇编生成，输出`.s`汇编文件。

### （二）Lava Runtime共用运行时库搭建

1. **代码抽离与封装**

    - 从LVM虚拟机中抽离**100+内置API、SDL2图形渲染逻辑、点阵字库操作、底层工具函数**，封装为纯C语言实现的静态库`liblava-rt.a`。

    - 去除运行时与虚拟机的耦合代码，仅保留对SDL2的依赖，保证运行时可独立编译、双模式共用。

2. **函数接口规范**

    - 统一运行时函数命名（如`lrt_draw_rect`、`lrt_draw_text`），明确参数列表与调用约定，匹配LAVA语言函数调用规则。

    - 保留点阵字库全部数据与渲染逻辑，无需修改原有文本显示功能。

3. **LVM适配改造**：修改LVM虚拟机，移除内置的API与图形实现，改为直接调用Lava Runtime，保证字节码模式与原生模式行为一致。

### （三）原生编译链路适配

1. **汇编与链接流程**：LC编译器生成`.s`汇编文件后，自动调用系统汇编器`as`生成目标文件（.o），再通过系统链接器`ld`完成链接。

2. **链接依赖配置**

    - 必链依赖：`liblava-rt.a`（共用运行时）、SDL2开发库（`libsdl2-dev`）、系统标准库。

    - 链接命令：自动拼接SDL2链接参数，保证图形功能正常链接，无需手动配置依赖。

### （四）调试功能兼容改造

1. **`-g`** **参数复用**：原生模式下保留`-g`调试参数，编译时生成源码行号、函数名与机器码地址的映射关系。

2. **DWARF调试信息生成**：将自定义调试映射表转换为DWARF格式，实现GDB源码级调试，支持断点、单步、变量查看、栈回溯。

3. **异常处理兼容**：原生程序触发内存访问错误、除零错误等异常时，沿用原有调试逻辑，打印源码级函数栈回溯，与LVM模式提示信息一致。

## 五、依赖工具与环境

### （一）编译依赖工具

|工具/库|来源|作用|
|---|---|---|
|LC编译器|自研|源码解析，生成字节码/原生汇编|
|as（汇编器）|系统binutils|将LC生成的`.s`汇编文件转为`.o`目标文件|
|ld（链接器）|系统binutils|链接目标文件、运行时库与系统库，生成可执行文件|
|liblava-rt.a|自研共用运行时|提供API、图形、字库核心实现，双模式共用|
|SDL2开发库（libsdl2-dev）|系统软件源|原生模式图形渲染底层依赖|
### （二）运行环境依赖

1. 字节码模式：LVM虚拟机、SDL2运行库

2. 原生模式：SDL2运行库、系统标准库，无其他额外依赖

## 六、具体实施步骤

### 阶段一：Lava Runtime运行时封装（1-2天）

1. 梳理LVM中内置API、图形、字库代码，完成抽离与解耦，编写`lava-rt.c`与`lava-rt.h`接口文件。

2. 编译生成`liblava-rt.a`静态库，测试运行时独立编译、SDL2调用正常。

3. 修改LVM虚拟机，替换为调用Lava Runtime，验证字节码模式功能无异常。

### 阶段二：LC编译器-native模块开发（3-5天）

1. 新增编译模式判断逻辑，实现`-native`参数解析。

2. 开发核心指令的汇编代码生成逻辑，完成运算、控制流、函数调用的汇编翻译。

3. 实现内置函数到Runtime函数的映射，完成图形API的汇编调用生成。

### 阶段三：汇编与链接流程对接（1-2天）

1. 配置LC编译器调用系统`as`、`ld`的命令逻辑，实现从汇编到可执行文件的自动生成。

2. 调试链接参数，确保`liblava-rt.a`与SDL2库正确链接，图形功能正常运行。

### 阶段四：调试功能适配（2-3天）

1. 实现`-native -g`模式下DWARF调试信息生成，对接GDB调试。

2. 验证异常栈回溯、源码定位功能，保证与LVM模式一致。

3. 测试GDB断点、单步、变量查看功能，完善调试信息。

### 阶段五：功能测试与优化（2-3天）

1. 双模式功能对比测试，验证运算、图形、字库、API完全一致。

2. 性能测试，对比原生模式与字节码模式的执行效率，优化汇编生成逻辑。

3. 修复编译、链接、运行中的bug，完善编译报错提示。

## 七、测试方案

### （一）功能测试

1. 基础功能测试：编写LAVA测试程序，验证变量、运算、控制流、函数调用在双模式下运行结果一致。

2. 图形功能测试：测试画点、线、矩形、文本绘制等图形API，原生模式与字节码模式显示效果一致。

3. 调试功能测试：`-g`模式下触发异常，验证源码级栈回溯；GDB调试原生程序，验证断点、单步、变量查看正常。

### （二）兼容性测试

1. 双模式兼容：同一套LAVA源码，分别通过默认模式、`-native`模式编译运行，功能无差异。

2. 平台兼容：优先适配Linux x86_64平台，后续验证ARM平台移植可行性。

### （三）性能测试

1. 纯运算程序性能对比，测试原生模式相比字节码模式的效率提升幅度。

2. 图形程序运行流畅度测试，验证原生SDL2渲染无性能损耗。

## 八、风险与应对措施

|风险点|应对措施|
|---|---|
|Lava Runtime抽离后，LVM模式功能异常|分步抽离代码，每完成一个模块就验证LVM运行，及时修复耦合问题|
|原生汇编生成错误，导致程序崩溃|先实现核心指令，逐步拓展，通过简单程序逐行调试汇编代码|
|GDB调试信息适配失败，无法源码调试|先实现基础行号映射，再逐步拓展变量、栈帧信息，借助DWARF工具调试|
|SDL2链接失败，图形功能无法运行|提前配置SDL2环境，编写标准链接脚本，固定链接参数|
|双模式行为不一致|建立共用运行时后，严格禁止双模式单独修改逻辑，统一通过Runtime迭代|
## 九、改造成果输出

1. 升级后的LC编译器：支持默认字节码、`-native`原生双编译模式

2. Lava Runtime共用运行时库（`liblava-rt.a`）

3. 改造后的LVM虚拟机（复用Runtime，逻辑更精简）

4. 完整的原生编译、运行、调试命令手册

5. 改造测试报告与使用文档

## 十、核心命令速查

|命令|功能说明|
|---|---|
|`lc test.lava`|默认编译，生成LVM字节码|
|`lc -g test.lava`|带调试信息编译字节码|
|`lvm test.lvm`|LVM运行字节码程序|
|`lc -native test.lava -o test`|原生编译，生成平台可执行文件|
|`lc -native -g test.lava -o test`|原生编译+生成GDB调试信息|
|`./test`|直接运行原生可执行文件|
|`gdb ./test`|GDB调试原生LAVA程序|

## 十一、TK_xxx -> lrt_xxx 映射表（图形+字体）

本节记录字节码指令到运行时函数的映射关系，用于指导 Lava Runtime API 实现。

### 映射表

| 字节码 | 虚拟机函数 | 运行时函数 | 说明 | 状态 |
|--------|-----------|-----------|------|------|
| 0x85 | `c_setscreen` | `lrt_set_screen` | 设置屏幕模式 | 待实现 |
| 0x86 | `c_updatelcd` | `lrt_refresh` | 刷新屏幕 | 已声明 |
| 0x88 | `c_writeblock` | `lrt_write_block` | 写入图形块 | 待实现 |
| 0x8A | `c_textout` | `lrt_textout` | 文本输出 | 已声明 |
| 0x8B | `c_block` | `lrt_box` | 填充矩形 | 已声明 |
| 0x8C | `c_rectangle` | `lrt_box` | 矩形边框 | 已声明 |
| 0x8E | `c_clearscreen` | `lrt_clear_screen` | 清屏 | 已声明 |
| 0x92 | `c_locate` | - | 定位光标 | VM专用 |
| 0x94 | `c_point` | `lrt_point` | 画点 | 已声明 |
| 0x95 | `c_getpoint` | `lrt_get_pixel` | 取点 | 待实现 |
| 0x96 | `c_line` | `lrt_line` | 画线 | 已声明 |
| 0x97 | `c_box` | `lrt_box` | 画矩形 | 已声明 |
| 0x98 | `c_circle` | `lrt_circle` | 画圆 | 已声明 |
| 0x99 | `c_ellipse` | `lrt_ellipse` | 画椭圆 | 已声明 |
| 0xC5 | `c_xdraw` | - | 特殊绘图 | VM专用 |
| 0xC7 | `c_getblock` | `lrt_get_block` | 获取图形块 | 待实现 |
| 0xCA | `c_fill` | - | 填充 | VM专用 |
| 0xCB | `c_setgraphmode` | `lrt_set_graph_mode` | 设置图形模式 | 待实现 |
| 0xCC | `c_setbgcolor` | `lrt_set_bgcolor` | 设置背景色 | 已声明 |
| 0xCD | `c_setfgcolor` | `lrt_set_fgcolor` | 设置前景色 | 已声明 |
| 0xCF | `c_fade` | `lrt_fade` | 淡入淡出 | 待实现 |
| 0xD5 | `c_setpalette` | `lrt_set_palette` | 设置调色板 | 已声明 |

### 状态说明

- **已声明**：函数已在 `lava_rt.h` 中声明，需在 `lava_rt.c` 中实现
- **待实现**：函数尚未声明，需添加接口并实现
- **VM专用**：虚拟机内部逻辑，不需要抽取到运行时

### 实现优先级

1. **高优先级**：基本绘图（point、line、box、circle、ellipse、clearscreen）
2. **中优先级**：文本输出、颜色设置、屏幕控制
3. **低优先级**：图形块操作、淡入淡出、调色板

## 十二、务实的实施路线

按仓库当前状态，最合理的下一步不是直接冲"原生代码生成"，而是先把"原生模式骨架"接起来。

当前 `lavaCC/main.c` 的参数解析和主流程都还没有 `-native` 分支。

### 推荐实施顺序

#### 步骤1：先做 `lc -native` 的"空跑链路"

在 `lavaCC/main.c` 里补上 `-native`、`--emit-asm`、`--target` 这类开关的参数解析。

先不要生成真汇编，只输出一个最小 `.s` 模板或直接报 `"native backend not implemented"`。

**这一步的价值**：把编译模式、输出文件名、错误路径、CLI 帮助先固定下来。

#### 步骤2：计划从 "AST 直出机器码" 改成 "先做字节码到汇编的实验后端"

当前前端和字节码生成已经成熟，直接从 AST/表达式层重做一套 backend 成本太高。

**更现实的路线**：先定义一个最小 native backend，只支持：

```
CONLONG / TK_ADD / TK_SUB / TK_MUL / TK_DIV / TK_LET
TK_JMP / TK_JMPE / TK_JMPN / TK_CALL / TK_EXIT
```

先拿纯计算程序跑通。这个切口最小，也最容易对照 VM 行为。

#### 步骤3：继续抽 runtime，但只抽"可复用 API 分发层"

不要一口气搬空 `lavaVM/lava.c`。

现在 lvm2 主要先复用了字库接口，图形和系统 API 仍大量留在 `lavaVM/lava.c`。

下一步先整理映射表（见上一节），先只覆盖图形 API 和字体相关，不要碰全部 100+ 系统函数。

#### 步骤4：先放弃 DWARF，保留 `-g` 为自己的映射文件

计划里写的 DWARF/GDB 太靠后了。

当前更实际的是复用现有 `.ldb` 机制，等原生最小程序能跑，再考虑把源码行号落到汇编注释或 `.loc`。

### 最小可执行任务

如果现在就要选一个具体任务开干，建议直接做这个：

```
任务：在 lavaCC/main.c 里新增 -native 参数和模式分支

具体步骤：
1. 新增 -native、--emit-asm、--target 参数解析
2. 新增 native_emit_stub()，输出最小汇编文件
3. 让 lc test_simple.c -native -o test_simple.s 至少能产物落盘
```

**这是最小、最稳、最能推进计划的一步。**

## 十三、实施进度（2026-04-11 更新）

### 测试总览

| 指标 | 数量 |
|------|------|
| 测试文件总数 | 131 |
| 编译通过 | 103 |
| 编译失败 | 28 |
| 运行通过 (PASS) | **27** |
| 运行失败 (FAIL) | 76 |

**运行失败分类：**
| 类型 | 数量 | 常见原因 |
|------|------|----------|
| SEGV (139) | 31 | 未实现指令 TODO、栈不平衡、数组/指针操作 |
| TIMEOUT (124) | 22 | GUI/SDL 程序、死循环（除零等） |
| OTHER | 17 | 非零退出码（如 return 非0值） |
| FPE (136) | 4 | 整数除零（除法指令未检查除数） |
| BUS (135) | 2 | 未对齐内存访问 |

**通过的 27 个测试用例：**
`array_param`, `basic_definition`, `basic_empty_main`, `basic_hello_world`, `b`, `control_break_continue`, `control_switch`, `define_comments`, `functions_recursive`, `int_array_test`, `io_printf_simple`, `operators_arithmetic`, `pointers_basic`, `simple_test`, `test_array`, `test_crash`, `test_hello`, `test_minimal`, `test_ptr_array`, `test_ptr_array_utf8`, `test_ptr_init`, `test_stack_overflow`, `test_str_ptr_debug`, `test_str_ptr_init`, `test_strs_access`, `variables_global_var`, `variables_local_var`

**覆盖的测试类别：**
- 基础输出 (hello world, printf)
- 变量定义 (局部/全局)
- 算术运算 (加减乘除取模)
- 控制流 (while, for, do-while, break, continue, switch)
- 函数 (递归、参数传递)
- 数组 (基本数组、参数传递、指针数组)
- 指针 (基本指针、字符串指针)
- 字符串 (字符串指针初始化、访问)

### 已完成工作

#### 1. lavaCC 编译器重构

| 模块 | 文件 | 说明 |
|------|------|------|
| Native 后端 | `native.c` / `native.h` | 字节码到汇编翻译器（~1700 行） |
| 语句处理 | `stmt.c` / `stmt.h` | 控制流语句处理函数 |
| 主程序 | `main.c` | 精简至 987 行（原 1499 行） |

**代码规模变化：**
- `main.c`: 1499 → 987 行（减少 512 行）
- `native.c`: ~1700 行（大幅扩展，含完整 x86_64 + arm64 双架构支持）
- 新增 `stmt.c`: 611 行

#### 2. `-native` 参数骨架

**新增参数：**
- `-native` - 原生编译模式
- `--emit-asm` - 只输出汇编文件
- `--target <arch>` - 目标架构（默认 x86_64）

**使用示例：**
```bash
lc test.c -native                    # 输出可执行文件
lc test.c -native --emit-asm         # 只输出 .s 汇编
lc test.c -native --target arm64     # 指定 ARM64 架构
```

#### 3. 字节码翻译器 `bc_to_asm()`

**已支持的指令（x86_64 + arm64）：**
| 类别 | 指令 | 说明 |
|------|------|------|
| 常量 | CONLONG, CONINT, CONCHAR, CONSTRING | 常量/字符串嵌入 .rodata |
| 变量读取 | VCHAR, VINT, VLONG, GCHAR, GINT, GLONG | 含类型编码地址解析 |
| 变量赋值 | LVCHAR, LVINT, LVLONG, LGCHAR, LGINT, LGLONG | 含类型宽度处理 |
| 数组访问 | ACHAR, AINT, ALONG | 数组元素读写 |
| 算术 | TK_ADD, TK_SUB, TK_MUL, TK_DIV, TK_MOD | 含快速运算（QADD/QSUB 等） |
| 移位 | TK_LSHIFT, TK_RSHIFT | 含快速移位（QLSHIFT/QRSHIFT 等） |
| 比较 | TK_EQL, TK_NEQ, TK_LEQ, TK_GEQ, TK_GT, TK_LS | 含快速比较（QEQU/QNEQ 等） |
| 逻辑 | TK_AND, TK_OR, TK_NOT, TK_and, TK_or, TK_not, TK_xor | |
| 增减量 | TK_INC, TK_inc, TK_DEC, TK_dec | 前置/后置 ++/-- |
| 跳转 | TK_JMP, TK_JMPE, TK_JMPN | 条件跳转通过 r15 寄存器 |
| 函数 | TK_CALL, TK_EXIT, TK_EXIT0 | 函数调用/返回 |
| 栈帧 | TK_SETSP, TK_ADDBP, TK_SUBBP | 栈帧管理，含局部变量分配 |
| 赋值 | TK_LET | 含全局变量类型编码解析 |
| I/O | TK_PRINTF, TK_PUTCHAR, TK_GETCHAR | 通过 lrt_stack_printf 包装 |
| 屏幕 | TK_SETSCREEN, TK_UPDATELCD, TK_REFRESH | 调用 lrt_xxx 运行时函数 |
| 绘图 | TK_BLOCK, TK_RECTANGLE, TK_CLEARSCREEN, TK_POINT, TK_LINE, TK_BOX, TK_CIRCLE, TK_ELLIPSE | 调用 lrt_xxx 运行时函数 |
| 颜色 | TK_SETGRAPH, TK_SETBG, TK_SETFG, TK_SETPALETTE, TK_FADE | 调用 lrt_xxx 运行时函数 |
| 数据块 | TK_WRITEBLOCK, TK_TEXTOUT, TK_GETBLOCK | 调用 lrt_xxx 运行时函数 |
| 调试 | TK_pop, TK_FUNCID | pop 值到 r15 供条件跳转 |

**总计：~70+ 条指令已翻译**

#### 4. 核心架构设计

**标签分类机制：**
- 函数入口标签（TK_CALL 目标）：生成完整的函数 prologue（push rbp, sub rsp）
- 跳转/循环标签（TK_JMP/JMPE/JMPN 目标）：仅输出标签符号，不生成 prologue

**栈操作模型：**
- LavaX VM 的 eval_stack 映射到 x86 系统栈（pushq/popq）
- TK_pop 使用 `movq (%rsp), %r15` 读取栈顶但不弹出，保持栈平衡
- TK_LET 区分原生指针地址和 LavaX 类型编码地址（`cmpq $127, %rdx; ja`）

**printf 可变参数处理：**
- 通过 `lrt_stack_printf(n, stack)` 运行时包装函数
- 接收 TK_VOID 值（参数个数）和栈指针
- 在运行时从栈上读取格式字符串和参数，支持 0-5 个参数

#### 5. lavaRuntime 运行时库

**已实现的函数：**
| 函数 | 说明 |
|------|------|
| `lrt_set_screen` | 设置屏幕模式 |
| `lrt_stack_printf` | 可变参数 printf 包装（native 后端专用） |
| `lrt_point` | 画点 |
| `lrt_line` | 画线 |
| `lrt_box` | 画矩形 |
| `lrt_circle` | 画圆 |
| `lrt_ellipse` | 画椭圆 |
| `lrt_textout` | 文本输出 |
| `lrt_clear_screen` | 清屏 |
| `lrt_refresh` | 刷新屏幕（占位） |
| `lrt_write_block` | 写入图形块 |
| `lrt_get_block` | 获取图形块 |
| `lrt_get_pixel` | 获取像素点 |
| `lrt_set_graph_mode` | 设置图形模式 |
| `lrt_fade` | 淡入淡出 |
| `lrt_set_palette` | 设置调色板 |
| `lrt_set_fgcolor` | 设置前景色 |
| `lrt_set_bgcolor` | 设置背景色 |

#### 6. 关键 bug 修复记录

| 日期 | 问题 | 修复 |
|------|------|------|
| 04-10 | 整数符号扩展错误 (movzwq→movswq) | LVINT/VINT 指令 |
| 04-10 | 变量存储大小错误 (movq→movw) | TK_LET 指令 |
| 04-11 | 所有标签都生成函数 prologue | 区分函数入口标签和跳转标签 |
| 04-11 | TK_pop 破坏栈平衡 | 改用 movq (%rsp), %r15 |
| 04-11 | TK_LET 误判原生指针为编码地址 | 添加 cmpq $127 高位过滤 |
| 04-11 | TK_INC/dec 未实现 | 实现前置/后置 ++/-- (4 条指令) |
| 04-11 | printf 固定参数数量导致段错误 | 引入 lrt_stack_printf 运行时包装 |

### 未完成的工作

#### 高优先级

1. **修复 76 个运行失败测试用例**
   - SEGV (31个)：数组操作、未实现指令、函数指针等
   - TIMEOUT (22个)：GUI/SDL 程序需要 SDL2 运行时环境
   - OTHER (17个)：非零退出码（程序逻辑问题）
   - FPE (4个)：整数除零保护
   - BUS (2个)：未对齐内存访问

2. **栈泄漏问题**
   - printf 调用后格式字符串残留在栈上，多次调用会导致栈不断增长
   - 需要在 TK_PRINTF 中计算并恢复正确的 rsp 偏移

3. **函数调用栈帧管理**
   - 多层函数调用时 rbp/rsp 管理可能存在问题
   - 需要验证函数参数传递和返回值

#### 中优先级

4. **浮点运算支持**
   - TK_ADDf, TK_SUBf 等浮点指令未翻译
   - 需要 x86 SSE/ARM NEON 指令支持

5. **指针运算**
   - TK_PTR, TK_IPTR, TK_LPTR 指针解引用指令
   - 字符串操作（strcpy, strlen 等）

6. **调试信息适配**
   - 保留 `-g` 为自己的映射文件
   - 后续考虑 `.loc` 指令和 DWARF

#### 低优先级

7. **ARM64 架构验证**
8. **性能优化（减少不必要的栈操作）**
9. **DWARF 调试信息生成**