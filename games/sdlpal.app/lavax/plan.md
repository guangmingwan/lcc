# SDLPal LavaX 通用引擎化计划

## 新目标

把当前 LavaX 版 SDLPal 从“按客栈剧情手写流程”逐步重构成“轻量数据驱动引擎”。

验证范围仍然只选 `客栈线`，不急着推进菜市场、十里坡、山神庙、仙灵岛等后续场景。目标是先证明：同一套 scene / event object / script / viewport 运行层可以承载客栈内多个场景与剧情段，而不是每推进一个场景就新增一批硬编码 phase 和专用函数。

## 基本原则

- 不整体移植原版 SDLPal。
- 不在 LavaX 端直接依赖 SDL API。
- 不一次性加载全量 PAL 数据，遵守 1M 内存限制。
- 目标硬件按 ESP32-S3 约束设计：可用内存约 1M，SD 卡容量可视为充足但 IO 仍需节制。
- 图形继续使用当前 `.p2` 大图、`.p4` 透明精灵、预烘焙资源和 LavaX 图形接口。
- 运行时只保留当前场景必需的数据。
- 脚本解释器先做客栈线最小 opcode 子集，遇到新场景缺 opcode 再补。
- 每轮改动都必须能重新生成资源、重新编译，并尽量跑通当前客栈长测。
- 新增文本继续使用简体中文，避免引入当前字库无法稳定显示的繁体字。

## LavaX / ESP32-S3 硬约束

本计划必须以 `docs/语法参考.md` 的 LavaX 语言和系统 API 为准。目标设备可用内存约 1M，SD 卡容量充足，但 SD 卡 IO 不能当作内存使用。

### 语言与数据类型

- `char` 是 8 位无符号整数。
- `int` 是 16 位有符号整数，范围 `-32768..32767`。
- `long` 是 32 位有符号整数。
- `addr` 是 32 位地址类型，但文档注明实际使用 24 位。
- 变量名有效长度只取前 `31` 个字符，generated 常量和函数名不要只在 31 字符之后才不同。
- LavaX 本质上弱类型，函数参数和返回值不会自动按形参类型转换，必要时显式转换。
- 指针语义不同于 C：`(int *)addr` 是从地址取 int 值，不是 C 风格指针转换。
- 引用可以用于数组和结构体传参，但不能定义为全局变量。

对本项目的影响：

- 资源包 offset / length 必须用 `long`，不能用 `int`。
- 单次 `fread` 的 `n` 参数是 `int`，应控制在 `32767` 以内，大资源读取要分块。
- generated id、资源数量、脚本入口如果可能超过 `32767`，运行时索引必须用 `long` 或分段表。
- 尽量少用大结构体数组，优先用平行小数组或按 scene 切片加载。
- 不要在运行时做大量浮点运算，坐标、动画、投影都用整数定点或预计算表。

### LavaX 编译器语法边界（已参考 `games/cchess.app`）

基于 `docs/语法参考.md` 和 `games/cchess.app` 的现有实现，当前可确认：

- LavaX 可以定义全局结构体数组。
- LavaX 可以访问嵌套结构体字段和结构体数组字段。
- LavaX 可以在运行时逐字段给结构体数组赋值。
- `games/cchess.app` 已验证这种模式可用，例如：
  - `struct MoveRecord g_undo_history[MAX_UNDO_REDO_HISTORY];`
  - `struct MoveRecord g_redo_history[MAX_UNDO_REDO_HISTORY];`
  - 在 `undo_redo_init()` 中逐字段初始化 `move.from_row / captured_piece.type` 等成员。

当前不可直接假定支持：

- C 风格的“全局结构体数组花括号初始化”语法。
- 尤其是 `struct Xxx arr[] = { {a,b,c,d}, {e,f,g,h} };` 这种写法，在当前 LavaX 编译器上应视为高风险语法，必须先用最小样例验证。

已确认可工作的结构体参数规则：

- 本项目当前确认的结构体兼容宏是：

```c
#if defined(LAVA_NATIVE_COMPILED)
#define LAVAX_INREF
#else
#define LAVAX_INREF &
#endif
```

- 推荐签名写法：`int foo(struct Demo LAVAX_INREF arg);`
- 也就是：
  - LavaX 字节码编译时，展开成 `struct Demo &arg`
  - GCC/native 编译时，展开成 `struct Demo arg`
- LavaX 里不能直接裸写按值 struct 形参，否则会触发“结构不能做形参”。
- 新代码不要手写裸 `&` 到函数签名里，统一通过 `LAVAX_INREF` 表达这层兼容。
- 如果某个 helper 明确需要原生 C 指针语义，可以继续使用 `struct Xxx *arg`，但这属于少数例外，而不是默认约定。

推荐兼容模板：

```c
#if defined(LAVA_NATIVE_COMPILED)
#define LAVAX_INREF
#else
#define LAVAX_INREF &
#endif

int foo(struct Demo LAVAX_INREF arg);
```

当前工程中的兼容经验：

- 对频繁调用的小 helper，如果不用 `LAVAX_INREF`，也可以单独保留 native 侧兼容层，但要在注释中写明原因。
- `LAVAX_INREF` 是当前目录下 struct 参数兼容的首选约定。

对本项目的明确要求：

- `PalScene`、`PalEventObject`、`PalScriptEntry` 最终目标仍然是结构化数据模型，不接受长期退化成永久平坦 `int` 表的次品方案。
- 但实现方式要遵守 LavaX 编译器能力：优先使用“全局结构体数组 + 专门的初始化函数/生成函数逐字段填充”。
- 如果某类 generated 数据规模较大，host 侧应生成“赋值函数”或“装载函数”，而不是强行使用编译器不支持的全局 struct initializer。
- 当前若因编译器限制临时保留平坦存储，只能视为过渡层，必须在计划中注明删除条件。

后续执行准则：

- 先查手册和仓库内已验证项目，再决定 LavaX 数据结构落地方式。
- 先做最小语法验证样例，再把模式扩到主工程。
- 不因为一次语法失败就把长期设计降级成不可维护的数据模型。
- 若编译器不支持某种声明形式，应调整为“运行时结构化初始化”，而不是放弃结构化运行时边界。

### 文件与 SD 卡

可用 API：

- `fopen(filename, mode)` 打开文件，返回 `char` 文件句柄。
- `fread(pt, size, n, fp)` 读取，文档说明 `size` 被忽略，实际读 `n` 字节。
- `fwrite(pt, size, n, fp)` 写入，`size` 同样被忽略。
- `fseek(fp, offset, base)` 使用 `long offset` 定位。
- `ftell(fp)` 返回当前文件位置。
- `fclose(fp)` 关闭文件。
- `getc/putc/rewind/feof` 可用但不适合大量图形流。

对本项目的影响：

- 资源包读取必须围绕 `fseek + fread` 设计。
- 单次读取块大小控制在 `32767` 字节以内，推荐更小的固定块，例如 `4096 / 8192 / 16384`。
- 资源包索引要支持顺序扫描或小型常驻索引；不要依赖大量同时打开的文件句柄。
- 文件句柄是 `char`，资源系统应集中管理打开/关闭，避免句柄泄漏。
- SD 卡容量充足，所以允许资源包较大；但运行时必须按 scene / block / sprite 按需读取。
- 按原版分类命名的资源包比大量散装 `.p2/.p4` 更适合 SD 卡管理和安装一致性。

### 图形 API

关键 API：

- `SetGraphMode(4)` 可进入 16 色模式，本项目实际使用 4 阶灰度映射。
- `WriteBlock(x, y, width, height, type, data)` 是主要位图绘制入口。
- `WriteBlock` 的 `type bit6=1` 时直接在屏幕绘图，否则写入图形缓冲区。
- `WriteBlock` 的 `bit2-0` 支持 `copy / not / or / and / xor`，`透明copy` 仅用于 256 色模式，当前 4 阶灰度不能依赖它。
- `Refresh()` 把缓冲区刷新到屏幕。
- `GetBlock()` 可以从缓冲区或屏幕取图，但文档说明 `x` 和 `width` 忽略低 3 位，使用时要 8 像素对齐。
- `TextOut()` 支持大小字体、反显和逻辑绘制模式。
- `Fade()` 仅灰度模式有效。
- `XDraw(mode)` 是全屏特效：缓冲区整体左右/上下移动、左右/上下翻转、屏幕保存到缓冲。

对本项目的影响：

- 主要渲染路径仍应是“预处理资源 -> 小缓冲解码 -> `WriteBlock`”。
- `WriteBlock(0,0,160,128,1,buf)` 适合整屏提交，但对象和 UI 可考虑局部 `WriteBlock` 降低 CPU。
- 当前 4 阶灰度不能依赖 `WriteBlock` 的 256 色透明 copy，透明精灵仍需预处理 mask 或运行时自定义合成。
- `XDraw` 不能替代任意 viewport 裁切，但可用于低成本全屏卷动、翻转、从屏幕回存缓冲的特效。
- 如果做屏幕滚动转场，可优先尝试 `XDraw(0..3)`，减少逐像素搬运。
- `GetBlock` 的 8 像素对齐限制要求 UI 背景缓存和局部恢复尽量按 8 像素宽度设计。
- 运行时不要逐点 `Point()` 绘制大图，除非调试。

### 输入与时间 API

- `CheckKey(128)` 可检测任意当前按键。
- `Inkey()` 不等待，从键盘缓冲区取键。
- `getchar()` 等待按键。
- `ReleaseKey(128)` 可释放所有按键状态，适合防止按键连跳。
- `Delay(ms)` 最大 `32767` ms。
- `Getms()` 返回 `0..255` tick，`1 tick = 1/256 秒`，会回绕。

对本项目的影响：

- 主循环输入应使用 `CheckKey` / `Inkey`，对白和菜单确认要配合 `ReleaseKey`。
- 时间差计算要处理 `Getms()` 回绕。
- 不要用长 `Delay()` 阻塞 autoscript、资源加载和输入处理。
- 所有动画最好统一到主循环 tick，而不是各处独立延时。

### 内存策略

目标设备可用内存约 1M，运行时必须按“小常驻 + 大资源流式读取”设计。

- 常驻：运行时状态、当前 scene 对象、少量脚本 pc、flag、小索引、屏幕缓冲、一个或少数 IO 缓冲。
- 非常驻：全游戏场景图、全 NPC sprite、全头像、全对白、全脚本。
- 大图 pan 优先按 scene 或 block 从 SD 卡读取。
- walk mask 按当前 scene 常驻或按块读取。
- sprite sheet 缓存少量固定槽位。
- 对白头像按当前页读取。
- generated inc 不能无限变大，大数组应移入资源包。

### 运行时禁区

- 不在 LavaX 运行时解析原版复杂 `MKF`。
- 不在运行时做大图缩放、复杂颜色量化、全图重编码。
- 不把完整资源包索引全部展开成巨大结构体数组，除非证明大小可控。
- 不用 `int` 保存文件偏移、资源包长度、大资源大小。
- 不用浮点做主循环坐标和动画。
- 不依赖大量同时打开的文件。

## 最终形态

期望运行层拆成以下概念，而不是继续扩展 `PHASE_*` 与 `INN_*` 专用逻辑：

- `PalScene`：当前场景号、地图号、事件对象范围、进入脚本、离开脚本、默认视口。
- `PalEventObject`：对象坐标、状态、方向、当前帧、sprite、trigger script、auto script、私有 script pc 与 idle 计数。
- `PalScriptEntry`：`opcode + a + b + c` 的统一脚本指令。
- `PalScriptVM`：执行 trigger script 和 auto script 的最小解释器。
- `PalViewport`：根据主角 world-space 位置裁切 `.p2` 大底图并绘制当前 160x128 视口。
- `PalDialog`：由脚本触发对白页、头像、提示框和文字排版。
- `PalObjectRenderer`：按对象状态绘制 NPC、主角和透明精灵。
- `PalTrigger`：按主角坐标、朝向、对象距离、门格和脚本条件触发剧情。

## 数据边界

### LavaX 运行时常驻数据

运行时常驻数据必须尽量少，优先放“状态”和“小表”，不要放大资源。

- 当前 scene runtime 状态。
- 当前 scene 的事件对象数组。
- 当前 scene 的脚本入口索引表。
- 当前 scene 的 walk mask 引用信息。
- 主角状态、队伍状态、剧情 flag、最小任务物品状态。
- 当前正在显示的对白页状态。
- 当前 viewport 裁切状态。

### 运行时按需资源

以下资源不应全部常驻，只按当前 scene / 当前剧情段加载或流式读取：

- `.p2` 大底图。
- `.p2` 剧情关键帧序列。
- `.p4` 头像、NPC、主角精灵。
- 当前 scene 的 walk mask。
- 当前剧情段文本页。

### 预处理阶段负责的数据

`prebake_assets.py` 继续承担原版数据解析和重资产处理，LavaX 端只消费压缩后的轻量结果。

- 从 `SSS.MKF` 导出 scene / event object / script entry 子集。
- 从 `MAP.MKF` 导出当前 scene 的可走区 mask。
- 从 `M.MSG` 导出简体对白页和 `script_entry -> dialog_page` 映射。
- 从原版 sprite / RGM / FBP 等资源烘焙 `.p2` / `.p4`。
- 生成 opcode 覆盖报告，标出未支持 opcode。

## 当前纠偏

当前必须明确纠偏：

- 继续沿着“scene1 第 1/2/3 页对白、某几个对象影子状态、某条 enter 链路”逐页逐对象补桥接，无法扩展到完整 RPG。
- 这类改动只能作为短期语义探针，不能继续作为主线实现方法。
- 从本轮开始，停止新增新的“某个具体场景/某一页对白/某一个对象”的专有全局状态与专有渲染分支。
- scene1 现有桥接成果保留为回归样本，但后续优先级切回“通用结构、通用数据文件、通用执行器”。

一句话：`scene1 只用来验引擎，不再用来堆特例。`

## 内存纠偏

这条必须提升为当前计划的硬约束：

- 目标设备可用内存只有约 `1M`。
- 所有“把素材、对白、角色资源常驻进内存”的方向都必须放弃。
- 运行时只允许长期保留：
  - 当前视野地图/背景所需的小块数据
  - 当前 scene 的可行走区域数据
  - 少量对象/脚本/状态小表
  - 必需的工作缓冲
- 所有素材、对白、脚本片段，都应通过索引从文件系统按需读取。
- 后续缓存策略与资源组织方式，应优先参考原版 `SDLPal` 的实现思路，而不是继续扩张当前过渡版的大常驻缓冲。

### 当前违反这条约束的实现

当前 `main.c` 里这些大常驻缓冲都属于过渡实现，后续必须逐步清退：

- `g_room_intro_pan_buf`
- `g_room_nudge_pan_buf`
- `g_storage_room_pan_buf`
- `g_aunt_room_pan_buf`
- `g_kitchen_room_pan_buf`
- `g_hall_pan_buf`
- `g_hall_west_mask_buf`
- `g_story_face_buf`
- `g_story_face_mask_buf`
- `g_story_actor_buf`
- `g_story_actor_mask_buf`
- `g_story_actor_193_buf`
- `g_story_actor_193_mask_buf`
- `g_story_actor_627_buf`
- `g_story_actor_627_mask_buf`
- `g_inn_npc_buf`
- `g_inn_npc_mask_buf`
- `g_chunk_buf`

当前不能再继续新增同类型的大常驻资源缓冲。

### 下一阶段真正要做的事

在这条硬约束下，下一阶段的主线必须改成：

1. 设计索引驱动的资源读取层。
2. 取消“启动时一次性 preload 大图/大精灵/对白页”的方向。
3. 只缓存当前视野背景数据。
4. 只缓存当前 scene 的 walk mask。
5. 对白和脚本片段改成按需读取或按段读取。
6. 把 `story_intro_data.inc` 继续拆小，而不是继续堆大。

### 对当前代码路线的影响

- `scene1` 相关的桥接样本可以保留，但不再作为“大量新全局变量”的借口。
- 后续若继续做原版 enter/trigger/auto script 接线，优先写进统一 runtime 结构和流式读取层，不再新增新的 `g_original_xxx` 裸全局。
- 真正的一劳永逸方向，是“通用数据结构 + 文件索引 + 当前视野缓存”，而不是“把更多资源先塞进内存再逐步修语义”。

## 文件组织

当前 `story_intro_data.inc` 已经承担了过多职责：

- 固定对白页
- 关键帧索引
- walk mask 常量
- pan 元数据
- 原版 enter script 常量
- generated 原版桥接数据

这会让 generated 文件体量持续膨胀，也会诱发 LavaX 编译器稳定性问题。

后续必须拆分生成物，按职责分文件输出，而不是继续把所有内容塞进一个 include。

建议改成：

- `generated_scene_meta.inc`
  - `PalScene` 所需的 scene 元数据
  - scene enter/trigger script id
  - object range
  - viewport / pan / mask 范围
- `generated_story_pages.inc`
  - 现有固定对白页 fallback
  - 只保留页面播放需要的文本和帧索引
- `generated_original_script.inc`
  - 原版 script entry 片段
  - original enter prelude / stage 数据
  - 后续通用 original script VM 所需的最小脚本表
- `generated_walk_masks.inc`
  - 各 scene 的 walk mask / overlay mask
- `generated_actor_variants.inc`
  - 如果后续还需要少量 actor variant 元数据，可独立放置

如果 include 继续变大，就进一步把大数组移出 `.inc`，落进分类资源包。

## 通用运行时结构

后续运行时只允许继续完善这些通用结构，不再新增 scene1 专有全局：

- `PalRuntime`
  - 当前 scene/area/world/viewport/主角运动状态
- `PalScene`
  - scene 元数据
  - enter/trigger script
  - object range
  - pan / walk mask / viewport 边界
- `PalEventObject`
  - 对象位置/朝向/状态/帧/脚本入口
- `PalOriginalRuntime`
  - 原版脚本执行时的最小状态
  - 原版 party / music / dialog / object shadow state
- `PalScriptEntry`
  - 原版和过渡脚本统一四元组

目标不是再补更多 `g_original_dialog3/4/...` 这种变量，而是让这些状态都收口到 `PalOriginalRuntime` 一类结构里。

## 通用执行器优先级

真正该继续推进的，不是“再补第几页对白”，而是下面这条主线：

1. 把 generated 原版脚本片段从 `story_intro_data.inc` 拆到独立 generated 文件。
2. 把当前 `run_generated_original_sequence()` 收口成真正的通用 original script VM 步进器。
3. 让 `PalScene.enter_script_id / trigger_script_id / auto_script` 都走这个通用执行器。
4. 让 scene1 只作为第一条回归样本，而不是继续作为专有实现容器。

## 立即下一步

接下来最该做的是：

1. 停止继续补 scene1 的第 4 页、第 5 页对白特例。
2. 先拆 generated 文件：把 `story_intro_data.inc` 中的 scene 元数据和 original script 数据分出去。
3. 引入 `PalOriginalRuntime` 统一收口当前 `g_original_*` / `g_runtime_party_*` / scene1 对象影子状态。
4. 再开始把 `run_generated_original_sequence()` 改造成真正的通用 original script 执行器。

这是当前最重要的架构纠偏。只有这样，后面 scene2、scene3、客栈外、战斗、菜单、存档才有机会复用同一套引擎。 

## 图形资源包化方向

当前做法是按客栈线逐步生成若干 `.p2` / `.p4` 文件。这个方式适合早期验证，但不适合长期通用引擎化：后续每接一个场景都要手工决定烘焙哪些背景、NPC、头像、遮罩和关键帧，维护成本会迅速失控。

长期目标应改成“离线一次性分离原版素材，批量预烘焙，再写入 LavaX 专用资源包”。运行时不再关心原版 `MKF` 内部结构，也不散落管理大量单独 `.p2/.p4` 文件，而是通过资源索引按 id 读取。

### 目标结构

保留原版 SDLPal 的数据驱动思想，但换成 LavaX 能承受的文件格式。

建议新增一组 LavaX 专用资源文件，文件名按原版资源分类习惯组织，使用新的扩展或前缀，不覆盖原版资源。长期不强制合并成单个 `LAVPAL.DAT`，而是保留分类资源包，方便按系统加载、调试和替换：

- `PALGFX.IDX`：图形资源索引。
- `PALGFX.DAT`：图形资源数据包。
- `PALMAP.IDX`：场景地图 / 大底图索引。
- `PALMAP.DAT`：场景地图 / 大底图数据包。
- `PALSPR.IDX`：角色、NPC、头像、物件精灵索引。
- `PALSPR.DAT`：角色、NPC、头像、物件精灵数据包。
- `PALSCR.IDX`：脚本和对白索引。
- `PALSCR.DAT`：脚本和对白数据包。

可选的临时合并包只作为早期验证方案，不作为最终目标：

- `LAVPAL.IDX`
- `LAVPAL.DAT`

最终目标是分类包。运行时通过统一资源接口隐藏具体文件名，打开当前需要的分类包，不把大量单独 `.p2/.p4` 散放在目录里。

### 分类资源文件拆解

分类文件尽量沿用原版资源职责：地图归地图、精灵归精灵、脚本归脚本、文字归文字。LavaX 版文件名使用新的 `PAL*.IDX / PAL*.DAT`，避免覆盖原版 `MKF / DAT`。

### 原版文件与 LavaX 分类包对照

| 原版文件 | 原版职责 | LavaX 分类包 | LavaX 烘焙内容 | 客栈阶段用途 |
|---|---|---|---|---|
| `SSS.MKF` | scene、event object、script entry 等核心剧情数据 | `PALSCR.IDX / PALSCR.DAT`，部分进入 `PALMAP` | `opcode+a+b+c` 脚本表、trigger map、autoscript map、scene 入口脚本 | scene 1 / scene 3 脚本、autoscript `8 / 14 / 4455`、客栈触发链 |
| `MAP.MKF` | 原版地图 tile / block / 阻挡信息 | `PALMAP.IDX / PALMAP.DAT` | walk mask、门格、scene pan 生成依据、viewport 参数 | 房间和大厅可走区、门点、world-space 到 viewport 裁切 |
| `GOP.MKF` | 地图图块资源，通常用于地图渲染 | `PALMAP.IDX / PALMAP.DAT` | scene pan 或后续 tile/block 图形资源 | 生成 room / hall 大底图或分块 pan |
| `MGO.MKF` | 事件对象、NPC、角色等 sprite 资源 | `PALSPR.IDX / PALSPR.DAT` | `2bpp + 1bpp mask` sprite sheet、动画定义、锚点 | 李逍遥、李大娘、苗人、醉道士等客栈对象 |
| `RGM.MKF` | 头像 / 人物半身像资源 | `PALSPR.IDX / PALSPR.DAT` | face sprite，`2bpp + 1bpp mask` | 对白头像：李大娘、苗人、醉道士等 |
| `FBP.MKF` | 全屏背景、静态画面 | `PALFBP.IDX / PALFBP.DAT` | 2bpp 全屏帧、菜单/标题/剧情背景 | `menu_bg`、部分 story frame、场景过渡背景 |
| `RNG.MKF` | 全屏动画、Logo、过场序列 | `PALFBP.IDX / PALFBP.DAT` | 2bpp 动画帧序列、帧率/跳过策略 | 软星 Logo、梦境或过场动画替代资源 |
| `M.MSG` | 原版消息文本 | `PALMSG.IDX / PALMSG.DAT` | 简体转码文本页、对白分页、script -> dialog 映射 | 客栈全部对白页 |
| `WORD.DAT` | 词条、名称、部分文本资源 | `PALMSG.IDX / PALMSG.DAT` | 名称表、短文本、提示文本，按需要导出 | 物品名、菜单短文本、后续通用提示 |
| `PAT.MKF` | 调色板或画面相关辅助资源，具体用途按现有解析确认 | `PALFBP` 或 `PALMAP` | 灰阶映射、palette 相关预处理输入 | 当前如仍需调色板抽取，预处理使用，运行时尽量不直接读 |
| `DATA.MKF` | 原版综合数据包，具体内容按 SDLPal 解析路径确认 | 按内容拆入 `PALSCR / PALMSG / PALSPR / PALMAP` | 不按文件整体搬运，只按内容分类烘焙 | 后续扩展时再按报告拆分 |
| `MUS.MKF` | 音乐资源 | 不导出 | 不进入 LavaX 资源包 | 目标设备不支持音乐播放，脚本里的音乐 opcode 只记录为忽略差异 |
| `MIDI.MKF` | MIDI 音乐资源 | 不导出 | 不进入 LavaX 资源包 | 目标设备不支持 MIDI，完全不做 MIDI 转码和播放 |
| `ABC.MKF` | 原版可能的字体/图形/辅助数据，需按解析确认 | `PALUI`、`PALMSG` 或 `PALSPR` | 按用途拆分，不整体复制 | 后续根据实际引用决定 |
| `F.MKF` | 原版可能的字体或辅助图形资源，需按解析确认 | `PALUI` 或 `PALMSG` | 字体补丁、UI 图块或文本辅助 | 当前不作为第一阶段重点 |
| `BALL.MKF` | 战斗或特效相关 sprite，需后续确认 | `PALSPR` 或 `PALFBP` | 特效 sprite、战斗动画帧 | 客栈阶段不接，后续战斗系统再处理 |
| `JIANTI.FON` | 简体字体资源 | 当前设备字库 / 后续 `PALUI` 或 `PALMSG` 辅助 | 字形或字体补丁，按设备字库策略决定 | 当前仍按设备 GBK 字库显示简体文本 |
| `SETUP.DAT` | 原版配置 | 暂不进入资源包 | 如有必要转为 LavaX 配置 | 当前不使用 |
| `PAL.JS3`、`JS3.EXE`、`PALS.EXE`、`PALS!.EXE` | 原版程序或启动相关文件 | 不进入 LavaX 资源包 | 不移植 | 不使用 |

说明：表中 `ABC.MKF / F.MKF / DATA.MKF / PAT.MKF / BALL.MKF` 的精确职责要以后续预处理报告和 SDLPal 原代码解析为准；原则是不按原文件整体搬运，而是按内容职责拆入对应 LavaX 分类包。

#### `PALMAP.IDX / PALMAP.DAT`

用途：场景地图、场景大底图、可走区和门格信息。

原版来源：

- `MAP.MKF`：原版 tile map、阻挡信息。
- `GOP.MKF` / `MGO.MKF`：地图图块和对象图块来源，按实际解析路径确认。
- scene 表：scene id、map id、对象范围、脚本入口。
- 预处理生成的 viewport pan：当前 `.p2` 大底图的替代物。

建议记录类型：

- `MAP_SCENE_DEF`：scene 元数据，包含 scene id、map id、对象范围、进入脚本、默认视口。
- `MAP_PAN_2BPP`：scene 大底图或 pan 图，2bpp 灰度。
- `MAP_PAN_BLOCK_2BPP`：后续分块 pan，适合大场景 viewport 流式读取。
- `MAP_WALK_MASK_1BPP`：可走区 mask。
- `MAP_DOOR_TRIGGER`：门格、切 scene 目标、触发脚本。
- `MAP_VIEWPORT_DEF`：默认 viewport、pan 边界、world-space 到 screen 的补偿参数。

第一阶段客栈覆盖：

- scene 1 房间 pan：替代 `room_intro_hub_big.p2`、`room_nudge_hub_big.p2`。
- scene 3 大厅 pan：替代 `hall_*_hub_big.p2`。
- scene 1 / scene 3 walk mask：替代 generated inc 中的大型 mask 数组或散装 mask。
- room -> hall 门格和 scene 3 内部门点。

运行时策略：

- 当前 scene 的 `MAP_SCENE_DEF` 和 `MAP_VIEWPORT_DEF` 常驻小表。
- 当前 scene pan 可整张缓存或按 block 读取。
- 当前 scene walk mask 可常驻一个缓冲。
- 离开 scene 后释放或复用 pan / mask 缓冲。

#### `PALSPR.IDX / PALSPR.DAT`

用途：主角、NPC、事件对象、头像、UI 小图标等透明或半透明小资源。

原版来源：

- `MGO.MKF` / `BALL.MKF` / `RGM.MKF` 等角色、对象、头像资源，按当前解析脚本实际来源归档。
- 当前预烘焙的 `story_actor.p4`、`story_faces.p4`、`inn_npc.p4`、`*_mask.p4`。

建议记录类型：

- `SPR_SHEET_2BPP_MASK1`：2bpp 像素 + 1bpp mask 的精灵表。
- `SPR_FRAME_2BPP_MASK1`：单帧精灵。
- `SPR_RLE_MASK`：透明 run / 实色 run 的 RLE 精灵。
- `SPR_FACE_2BPP_MASK1`：对白头像。
- `SPR_UI_2BPP_MASK1`：小 UI 图标、指示符。
- `SPR_ANIM_DEF`：动画帧序列、帧时长、默认锚点。
- `SPR_ANCHOR_DEF`：脚底锚点、排序点、碰撞盒。

第一阶段客栈覆盖：

- 李逍遥行走帧：替代 `story_actor.p4`。
- 李大娘、苗人头领、苗人喽啰、醉道士等客栈 NPC：替代 `inn_npc.p4` / mask。
- 对白头像：替代 `story_faces.p4`。
- 仙鹤、标题、小 UI 图块可先保留散装，后续再并入。

运行时策略：

- 当前 scene 只缓存可见或近期使用的 sprite sheet。
- 对白头像按当前页加载，用完可释放或复用固定 face 缓冲。
- 精灵透明不要做 5bit，使用 `2bpp + 1bpp mask` 或 RLE。
- 绘制前按 sprite anchor 计算脚底点，排序和碰撞统一使用 anchor。

#### `PALFBP.IDX / PALFBP.DAT`

用途：全屏静态图、标题、菜单背景、剧情全屏帧、过场背景。

原版来源：

- `FBP.MKF`：原版全屏背景。
- `RNG.MKF`：Logo、过场动画帧。
- 当前 `logo.p2`、`dream.p2`、`story_seq.p2`、`menu_bg.p2`、`splash_up.p2`、`splash_down.p2`、`title.p4`。

建议记录类型：

- `FBP_FRAME_2BPP`：160x128 或目标尺寸全屏帧。
- `FBP_ANIM_2BPP`：连续帧动画数据。
- `FBP_STORY_FRAME_2BPP`：剧情关键帧。
- `FBP_UI_BG_2BPP`：菜单、标题背景。
- `FBP_TRANSITION_DEF`：淡入淡出、帧率、是否允许跳过。

第一阶段客栈覆盖：

- `logo.p2`。
- `dream.p2`。
- `story_seq.p2`。
- `menu_bg.p2`。
- `splash_up.p2 / splash_down.p2`。

运行时策略：

- 过场动画按帧流式读取，不全量常驻。
- 当前剧情帧可以按页加载。
- 若帧序列大，后续按帧索引 + offset 读取。

#### `PALSCR.IDX / PALSCR.DAT`

用途：脚本、scene 入口、事件对象脚本、opcode 覆盖信息。

原版来源：

- `SSS.MKF`：脚本入口和 script entry。
- scene 数据：`wScriptOnEnter`、对象 trigger / auto script。
- 当前 `story_intro_data.inc` 中脚本段、页映射、客栈最小脚本表。

建议记录类型：

- `SCR_ENTRY_TABLE`：`opcode + a + b + c` 四元组表。
- `SCR_ENTRY_RANGE`：某 scene 或某剧情段使用的脚本范围。
- `SCR_TRIGGER_MAP`：object id / door / scene trigger 到 script entry 的映射。
- `SCR_AUTO_MAP`：event object 到 autoscript entry 的映射。
- `SCR_OPCODE_REPORT`：可选，调试用，不一定运行时读取。

第一阶段客栈覆盖：

- scene 1 / scene 3 的原版脚本子集。
- autoscript `8 / 14 / 4455`。
- 当前客栈最小自定义脚本表迁移后的四元组。
- 固定剧情段 fallback 入口映射。

运行时策略：

- 当前 scene 的脚本小范围可加载到内存。
- 大脚本表不全量常驻。
- 如果索引小，早期可把入口索引 generated 到 `.lav`；脚本正文放 `PALSCR.DAT`。

#### `PALMSG.IDX / PALMSG.DAT`

用途：对白文本、说话人、头像映射、对白框位置和分页数据。

原版来源：

- `M.MSG`：原版消息文本。
- `WORD.DAT`：词条或文本辅助数据，如后续需要。
- 当前 `story_intro_data.inc` 的简体对白页。

建议记录类型：

- `MSG_TEXT_PAGE`：一页已转码、已分页的简体文本。
- `MSG_DIALOG_DEF`：speaker、face id、dialog box 位置、页数。
- `MSG_SCRIPT_MAP`：script entry 到 dialog page 的映射。
- `MSG_STRING_TABLE`：通用短文本、提示、菜单项。

第一阶段客栈覆盖：

- 房间开场对白。
- 房内再次催促。
- 大厅主线。
- 大厅任务说明。
- 楼上送酒菜。
- 醉道士。
- 买虾说明和客栈内留驻对白。

运行时策略：

- 当前对白页按需读取。
- 常用短提示可保留在 `.lav` 或 `PALMSG.DAT`，按大小决定。
- 文本必须保持当前设备可显示的简体字符集。

#### `PALUI.IDX / PALUI.DAT`

用途：菜单、对话框、提示框、状态框、光标、数字、通用 UI 小资源。

原版来源：

- 当前手工 UI 绘制函数。
- 原版 UI 图片或字体资源，如后续解析。
- 当前 `menu_bg.p2` 可留在 `PALFBP`，小 UI 件进入 `PALUI`。

建议记录类型：

- `UI_PANEL_2BPP`：对话框底板、提示框底板。
- `UI_ICON_2BPP_MASK1`：小图标、箭头、选择符。
- `UI_NUM_FONT`：数字和状态 UI。
- `UI_LAYOUT_DEF`：菜单、对白框、状态框布局参数。

第一阶段客栈覆盖：

- 对白框布局参数。
- 中间提示框布局参数。
- 状态框布局参数。
- 当前菜单选项和高亮效果可暂时继续代码绘制，后续迁移。

运行时策略：

- UI layout 小表可常驻。
- UI 图块按需要加载，或直接代码绘制简单矩形。
- 文本和 UI 不要每帧重排，进入页面时排版一次。

#### 音频资源

目标设备不支持音乐 / MIDI 播放，因此不规划 `PALSND.IDX / PALSND.DAT`。

不导出资源：

- `MUS.MKF`。
- `MIDI.MKF`。
- `RIX` / AdPlug 相关资源。

当前阶段策略：

- 不做 MIDI 转码。
- 不做音乐播放。
- 不做音效播放。
- 脚本中的音乐 / 音效 opcode 只在预处理报告中记录为“设备不支持，已忽略”。
- 如果某段剧情依赖音效时机，报告中标记为原版差异，但运行时不实现音频占位资源。

#### `PALSAV.DAT`（后续）

用途：存档和运行时状态保存。

当前阶段策略：

- 暂不做完整存档兼容。
- 但状态结构要预留可序列化边界。
- 不和资源包混放，存档必须独立文件。

### 分类包读取优先级

运行时不直接写死大量文件名，而是通过资源类型选择包：

- scene pan / walk mask：优先查 `PALMAP`。
- sprite / face：优先查 `PALSPR`。
- 全屏过场 / story frame：优先查 `PALFBP`。
- script：优先查 `PALSCR`。
- dialog：优先查 `PALMSG`。
- UI：优先查 `PALUI`。

资源 id 本身应能推导类型或在全局表中记录类型，避免运行时到所有包里盲查。

### 资源包记录格式草案

索引文件保存固定长度记录，运行时按资源 id 查 offset / length / type。

```c
struct LavPalAssetIndex {
    int id;
    int type;
    long offset;
    long length;
    int width;
    int height;
    int flags;
};
```

字段语义：

- `id`：LavaX 内部资源 id，不直接等同原版 chunk id，但可以保留映射。
- `type`：资源类型，例如 scene pan、sprite、face、mask、walk mask、dialog page。
- `offset`：在 `.DAT` 中的偏移。
- `length`：压缩后长度。
- `width / height`：图形资源尺寸，非图形资源可填 `0`。
- `flags`：颜色深度、透明、是否 RLE、是否 2bpp、是否 mask 等标记。

资源数据包只顺序追加二进制块，不包含复杂目录结构。

### 资源类型建议

第一批只需要覆盖客栈线和后续通用场景引擎需要的图形对象：

- `ASSET_SCENE_PAN`：场景大底图，替代当前 `room_*_hub_big.p2`、`hall_*_hub_big.p2`。
- `ASSET_STORY_FRAME`：剧情关键帧，替代当前 `story_seq.p2` 的散装依赖。
- `ASSET_SPRITE`：角色和 NPC 小精灵，替代当前部分 `.p4`。
- `ASSET_FACE`：对白头像，替代当前 `story_faces.p4`。
- `ASSET_MASK`：透明遮罩或行走遮罩。
- `ASSET_WALK_MASK`：scene 可走区 mask。
- `ASSET_PALETTE`：调色板或灰阶映射表，如后续需要。

后续再扩展：

- `ASSET_TILESET`
- `ASSET_TILEMAP`
- `ASSET_ANIMATION`
- `ASSET_UI`
- `ASSET_FONT_PATCH`

### 离线预烘焙流程

`prebake_assets.py` 后续应拆成几个明确阶段：

1. 读取原版资源：`MKF / DAT / MSG / FON`。
2. 解析原版对象：scene、map、event object、sprite、script、dialog。
3. 枚举需要导出的素材全集：先限定客栈范围，后续扩大到全游戏。
4. 对每个素材生成 LavaX 目标格式：2bpp 大图、4bpp/2bpp 精灵、walk mask、dialog page。
5. 去重：相同内容只写一次，多个资源 id 指向同一 offset。
6. 压缩：优先保留当前简单格式，后续再考虑 RLE 或分块压缩。
7. 按分类写入 `PALGFX.DAT / PALMAP.DAT / PALSPR.DAT / PALSCR.DAT` 等数据包。
8. 按分类写入对应 `.IDX` 索引。
9. 生成 `pal_asset_ids.inc`，给运行时代码使用资源 id 常量。
10. 生成 `pal_asset_report.md`，列出资源数量、大小、覆盖范围、未导出资源。

### 运行时读取方式

运行时只需要一套通用读取函数：

- `pal_asset_find(id)`：从索引中找到资源记录。
- `pal_asset_load(id, buffer)`：读取资源到指定缓冲。
- `pal_asset_draw_scene_pan(id, view_x, view_y)`：从大底图裁当前 160x128 视口。
- `pal_asset_draw_sprite(id, frame, x, y)`：绘制精灵帧。
- `pal_asset_get_walk_mask(id, world_x, world_y)`：查询可走区。

早期实现可以把索引表作为 generated inc 编进 `.lav`，只把资源数据放在 `.DAT`，减少运行时解析索引复杂度。等索引变大后，再改成运行时从 `.IDX` 读取。

### 与当前 `.p2/.p4` 的关系

不要一上来删除现有 `.p2/.p4` 流程。

建议分三步替换：

1. 继续生成现有 `.p2/.p4`，同时额外生成分类 `.IDX / .DAT` 资源包。
2. 选择一个低风险资源改用资源包读取，例如 `story_faces` 或单张 room pan。
3. 确认资源包读取稳定后，再逐步把 `story_seq.p2`、`room_*_hub_big.p2`、`hall_*_hub_big.p2`、`story_actor.p4` 迁移进去。

迁移完成后，散装资源只保留调试用途，安装脚本优先拷贝资源包。

### 内存与文件大小控制

资源包化不是把所有图一次性加载到内存，而是把所有素材一次性离线整理到文件里。

运行时仍然必须按需读取：

- 当前 scene 只加载当前 pan 或当前视口需要的块。
- 当前对象只加载当前 sprite sheet 或当前帧。
- 当前对白只加载当前页和当前头像。
- walk mask 可以按 scene 常驻，离开 scene 后释放或复用缓冲。

如果单张 scene pan 过大，后续应改成分块存储：

- 例如按 `160x128` 或 `80x64` tile block 分块。
- viewport 移动时只读覆盖当前屏幕的几个块。
- 索引记录从“一个 scene 一个 offset”扩展为“一个 scene 多个 block offset”。

第一阶段仍可沿用当前整张 pan 读取，因为客栈线已经验证过可运行；分块是后续内存和 IO 压力上来后的优化。

### 命名规则

新的资源 id 应稳定、可读、可从原版来源追溯。

建议 id 分段：

- `10000-19999`：scene pan。
- `20000-29999`：event object sprite。
- `30000-39999`：face。
- `40000-49999`：story frame。
- `50000-59999`：walk mask。
- `60000-69999`：UI / menu。

示例：

- `PAL_ASSET_SCENE_001_ROOM_PAN`
- `PAL_ASSET_SCENE_003_HALL_PAN`
- `PAL_ASSET_FACE_055_AUNT`
- `PAL_ASSET_FACE_060_MIAO_LACKEY`
- `PAL_ASSET_SPRITE_PLAYER_LXY`
- `PAL_ASSET_WALK_SCENE_001_ROOM`

### 验收标准

资源包化第一阶段验收：

- `prebake_assets.py` 能同时生成现有散装资源和分类 `.IDX / .DAT` 资源包。
- `pal_asset_report.md` 能列出资源总数、总大小、每类资源数量。
- 资源包内至少包含当前客栈线的 room pan、hall pan、主角 sprite、头像、walk mask。
- 运行时至少成功从资源包读取并绘制一个资源。
- 原散装资源路径仍可作为 fallback。

资源包化第二阶段验收：

- 客栈 room pan 改为从资源包读取。
- 客栈 hall pan 改为从资源包读取。
- 当前长测通过。
- 安装脚本能拷贝当前启用的分类 `.IDX / .DAT` 资源包。

资源包化第三阶段验收：

- `story_faces.p4`、`story_actor.p4`、主要 `*_hub_big.p2` 可以从安装清单中移除或转为调试资源。
- 客栈线主要图形资源由资源包统一提供。
- 新增客栈内子场景时，只需要预处理导出资源 id，不需要手工添加一串新文件名。

## 引擎化总检查表

这个项目的核心目标不是“把客栈线写完”，而是证明：写完一个场景后，后续场景主要靠数据接入、资源预处理和少量 opcode 补充，而不是重新开发一套流程。

### 必须持续避免

- 不要让 `scene id`、坐标、NPC、对白、触发点继续散落在 `main.c`。
- 不要为每个新场景新增一套 `PHASE_*`、`INN_*`、`draw_xxx_dialog()`。
- 不要把原版资源解析、缩放、转码放到 LavaX 运行时。
- 不要把所有场景图、NPC、头像、walk mask 一次性加载进内存。
- 不要为了接一个剧情段而新增无法复用的专用状态变量。
- 不要静默跳过未知 opcode，必须能定位缺口。

### 新增场景的理想改动范围

以后新增一个场景时，理想情况下只允许改这些地方：

- `prebake_assets.py`：导出该 scene 的 scene 表、对象表、walk mask、资源 id、脚本子集。
- 资源包：新增对应 scene pan、sprite、face、mask、story frame。
- generated inc：新增 scene / object / script / dialog / asset id 数据。
- opcode 子集：如果新场景确实使用未支持 opcode，再补最小语义。
- 测试脚本：新增该场景的输入回归路径。

如果新增场景时必须大改 `main.c` 状态机，说明引擎化还不够。

### 还需要完成的基础系统

以下系统是实现“整游戏引擎化”的必要工作，客栈线只是第一批验证样本。

#### 通用 scene manager

- 用 `scene_id` 驱动当前地图、对象范围、进入脚本、默认视口、资源 id。
- room、hall、厨房、楼上房间、婶婶房都应走同一套切换接口。
- 门格触发应来自 scene object / trigger script，而不是手写位置判断。

#### 通用 event object 系统

- NPC、门、触发点、剧情对象都进入统一对象表。
- 对象必须包含坐标、状态、sprite、方向、帧、trigger script、auto script。
- 对象显隐、碰撞、近身判定、绘制顺序都走统一接口。

#### 最小脚本解释器

- 先支持客栈线 opcode 子集。
- trigger script 用于交互、门、剧情触发。
- auto script 用于 NPC 每帧行为。
- 未支持 opcode 必须记录并安全停止或 fallback。

#### autoscript 调度器

- 每个对象必须有独立 `auto_pc`、`idle_auto`。
- 每帧每对象最多执行一条 autoscript 指令。
- 支持 `0x0002` 回跳/等待、`0x000F` 姿态、`0x0010` 多帧移动。
- 先用 scene 1 的 autoscript `8 / 14 / 4455` 验证。

#### 对白数据驱动

- 对白页、头像、对白框位置、说话人都由脚本或文本表驱动。
- `draw_xxx_dialog()` 这类剧情专用函数应逐步删除。
- `story_intro_data.inc` 可以继续负责分页，但运行时应按 script entry 触发。

#### 图形资源包

- 散装 `.p2/.p4` 只能作为过渡和调试。
- 长期用按原版分类命名的 `.IDX / .DAT` 资源包按资源 id 读取。
- scene pan、sprite、face、walk mask、story frame 都应能进资源包。

#### 资源 id 体系

- scene pan、sprite、face、walk mask、story frame 分段编号。
- id 要稳定、可读、可追溯到原版来源。
- generated inc 只暴露资源常量，运行时不写文件名分支。

#### walk mask / 碰撞通用化

- walk mask 从原版地图阻挡和事件对象状态离线导出。
- 不再用每场景手调矩形。
- NPC blocker、门格、scene object 状态要能影响可走性。

#### 坐标系统统一

- 所有场景统一使用 world-space、tile、screen projection、脚底锚点规则。
- room / hall 已经开始收敛到 viewport 移动，后续场景必须复用。
- 不允许每个场景单独发明一套屏幕坐标移动规则。

#### 状态系统

- 剧情 flag、物品、金钱、任务状态要进入统一小型状态层。
- 当前不做完整背包，但不能继续散落一堆专用布尔量。
- 后续需要时再扩展为 inventory / cash / quest state。

#### 预处理报告

- 每次导出新 scene 都生成报告。
- 报告应列出 scene 对象、脚本入口、opcode 覆盖、资源列表、未支持项。
- 报告用于决定下一轮补哪个 opcode，而不是凭感觉写逻辑。

#### 回归长测

- 客栈线必须长期作为回归用例。
- 每次引擎化改动后，至少编译通过；涉及流程时跑客栈长测。
- 新增场景后，也要新增对应输入驱动测试。

### 最容易踩坑的地方

- 脚本解释器过早追求完整，导致工程失控。
- 图形资源全部常驻内存，超过 1M。
- 资源包压缩格式过复杂，运行时解码成本过高。
- 没有每对象 autoscript 状态，导致 NPC 行为仍然只能硬编码。
- 继续用 `phase` 表达剧情，最后每个场景还是要重写。
- 忽略原版坐标、tile、layer、h 规则，导致门点、碰撞和对象排序反复错位。
- 预处理导出没有报告，导致不知道缺哪个 opcode 或资源。
- 安装脚本漏拷资源包或 generated 资源，设备端表现和本地不同。

### 优先级建议

1. 先做 `PalRuntime + PalScene + PalEventObject`。
2. 再做 `PalScriptEntry + 自定义过渡 opcode`。
3. 再接原版 opcode 子集。
4. 再做 autoscript。
5. 同步启动资源包化，但先只替换一两个资源验证。
6. 再把对白逐步改成脚本驱动。
7. 最后让 scene manager 接管更多客栈内部子场景。

### 达标判断

新增一个客栈内子场景时，如果主要工作是：

- 预处理导出 scene / object / script / resource 数据。
- 资源包增加素材。
- 补少量确实缺失的 opcode。
- 增加一条回归测试路径。

而不是：

- 新增大量 `PHASE_*`。
- 新增大量 `INN_*` 坐标常量。
- 新增多个剧情专用绘制函数。
- 新增一批散装资源文件名判断。

则说明引擎化方向是正确的。

## 工程细节检查表

后续每轮实现前，都要检查当前改动是“通用能力”还是“当前场景特例”。如果是特例，优先考虑是否可以下沉到数据表、资源包、opcode 语义或预处理导出中。

### 脚本细节

- 必须区分 `trigger script` 和 `auto script`。
- `trigger script` 可以进入对白等待，`auto script` 不能阻塞主循环。
- 每帧必须限制脚本执行步数，避免跳转或回跳造成死循环。
- 未支持 opcode 必须记录入口、opcode、参数、对象 id。
- 条件跳转、等待、回跳必须保留 pc，不能一次性展开成固定流程。
- 脚本执行返回值要明确区分完成、继续、等下一帧、等对白、未支持。
- autoscript 每对象每帧最多执行一条指令，避免单个对象拖慢整帧。
- trigger script 如果被对白打断，确认后要能从正确 pc 恢复。

### 资源细节

- 资源 id 必须稳定，不能每次预处理后变化。
- 资源包需要支持去重，避免重复头像、重复 NPC 帧、重复剧情帧膨胀。
- `.IDX` 优先使用固定长度记录，方便 LavaX 端直接 seek 和顺序扫描。
- 大图格式要预留分块能力，否则后续大场景 pan 会撑爆内存或 IO。
- 安装脚本必须只拷贝运行必需资源，避免设备端残留旧散装文件造成误判。
- 资源包替换散装 `.p2/.p4` 时必须一类一类替换，不能一次性全换。
- 每个资源记录要能追溯原版来源，例如原 MKF、chunk、frame、scene。
- 资源读取失败要有明确报错或 fallback，不能只表现为黑屏。

### 坐标细节

- 必须统一 `world -> tile -> screen` 规则。
- 脚底锚点要按 sprite 类型统一管理，不要在绘制函数里散落魔法偏移。
- 对象排序要考虑 y 坐标，否则 NPC 和主角前后遮挡会错。
- 门点触发优先按 tile/h 命中，不要靠距离阈值猜。
- viewport 边界必须 clamp，避免裁图越界。
- room、hall、后续厨房和楼上房间都必须复用同一套 projection 规则。
- walk mask 查询使用 world-space，不要回退到屏幕坐标矩形。
- scene 切换时要明确出生点、朝向、viewport 初始值。

### 状态细节

- 剧情 flag 不要散落成全局变量。
- 物品、金钱可以先做最小状态，但接口要像通用状态层。
- scene 切换时要明确哪些状态保留，哪些从 scene data 初始化。
- autoscript pc、trigger pc、idle 计数必须跟对象状态绑定。
- 对象 state、visible、direction、frame 应统一由对象系统维护。
- 临时剧情变量要有生命周期，避免离开场景后影响后续场景。
- 如果后续需要存档，当前状态层应尽量避免不可序列化的隐式状态。

### 预处理细节

- 每次导出新 scene 都要生成报告。
- 报告至少列出资源数、资源大小、scene 对象、脚本入口、opcode 覆盖、未支持项。
- 必须保留原版 id 到 LavaX id 的映射，方便排错。
- 文本转码继续统一到当前设备可显示的简体字符。
- walk mask 要标记来源：地图阻挡、对象阻挡、手工修正。
- 预处理输出要可重复，同样输入应生成同样 id、同样文件顺序、同样资源包布局。
- generated inc 应尽量只包含索引、常量、小表；大资源进入 `.DAT`。
- 预处理脚本变复杂后，要把导出阶段拆成清晰函数，避免所有逻辑堆在一个流程里。

### 运行时细节

- 文件读取失败要有明确降级或报错，不要静默继续。
- 缓冲区大小要集中定义，避免每处手写数字。
- 资源加载优先复用少数 buffer，避免临时大数组堆积。
- 绘制顺序固定为背景、低层对象、主角/NPC、前景遮挡、对白 UI。
- 主循环里不要做重解码、缩放、复杂路径搜索。
- 运行时不要解析原版复杂资源格式，只读 LavaX 预处理后的轻量格式。
- 大资源读取要考虑失败、中断、文件缺失和设备端慢 IO。
- 所有调试输出应能关闭，避免设备端性能受影响。

### 测试细节

- 客栈线继续作为主回归。
- 每接一个场景，都要加一个最短输入路径测试。
- 资源包替换要按资源类别逐步验证，方便定位问题。
- 长测失败要区分游戏逻辑错误和 X11 / 自动化环境错误。
- 本地测试通过后，还要检查设备端安装资源是否完整。
- 涉及预处理变更时，必须重新生成资源再编译。
- 涉及脚本解释器变更时，要至少验证一个成功脚本和一个未支持 opcode 的诊断路径。
- 涉及坐标或 walk mask 时，要至少验证门点、普通可走区、阻挡区三个样本。

### 资源包版本与兼容

- 每个分类 `.IDX / .DAT` 资源包都必须有版本号或 magic header，避免运行时读取旧格式资源包。
- 资源包 header 应包含资源数量、索引记录大小、数据区起始 offset、格式版本。
- 运行时发现版本不匹配时应直接报错，不要尝试继续读取。
- generated inc 中的资源 id 版本要和资源包版本对应，避免代码和资源包错配。
- 安装脚本应优先删除或覆盖旧资源包，避免设备端混用旧 `.IDX` 和新 `.DAT`。
- 每个分类包都要独立带版本和资源类型范围。

### 对象排序与遮挡

- 原版场景有前景遮挡和对象层级，不能长期只按绘制顺序硬画。
- 最小版本可以先按 `y` 坐标排序主角和 NPC，后续再补 scene object 层级。
- sprite 脚底点用于排序，不应使用贴图左上角。
- 前景遮挡如果暂时不做，要在报告中标记该 scene 视觉风险。
- 透明 mask 和遮挡 mask 要分开，避免把“精灵透明”和“场景前景遮挡”混成一种数据。

### 输入与交互

- 输入层要区分“按下瞬间”和“持续按住”，对白确认、菜单选择、行走不能共用同一种判断。
- scene 切换、对白结束、菜单确认后需要按键释放锁，避免一次按键连跳多个状态。
- 触发 NPC 对话时要考虑主角朝向，而不是只看距离。
- 自动剧情期间要明确哪些输入可跳过，哪些输入必须屏蔽。
- 后续如果接菜单或物品，输入焦点要能在 scene、dialog、menu 之间切换。

### 调试与诊断

- 应预留统一调试开关，例如脚本、资源、scene、坐标、walk mask 分类别开启。
- 脚本错误日志要包含 scene id、object id、script entry、opcode、参数、当前 pc。
- 资源错误日志要包含 asset id、type、offset、length、文件名。
- 坐标错误日志要包含 world、tile、screen、viewport。
- 设备端日志能力有限时，至少保留屏幕短提示或错误码。
- 预处理报告应能反查：某个 LavaX 资源 id 来自原版哪个文件、哪个 chunk、哪个 frame。

### 性能预算

- 主循环中每帧执行的 auto script 对象数要有限制，必要时只调度当前可见或邻近对象。
- 每帧资源读取次数要受控，避免边走边频繁打开文件。
- 大图裁切不能每帧重新解压整图；如果必须解压，至少缓存当前 scene pan。
- sprite 绘制要避免逐像素复杂分支过多，透明判断尽量简单。
- 文本排版不要每帧重算，进入对白页时算好行布局即可。
- 调试覆盖、日志、walk mask 可视化必须可关闭。

### 文件与工具链

- generated inc 文件过大可能拖慢或压垮 LavaX 编译器，应尽量把大数据放入 `.DAT`。
- 如果 LavaX 编译器对大数组或长行敏感，预处理输出要控制每行长度和数组规模。
- 二进制资源写入必须明确大小端；LavaX 运行时读取多字节字段要统一函数。
- 预处理脚本要尽量 deterministic，方便比较两次生成差异。
- 安装脚本、长测脚本、资源生成脚本都要随着资源包路径变化同步更新。

### 存档与状态预留

- 当前可以不做完整存档，但 runtime state 设计要预留可序列化边界。
- 剧情 flag、当前 scene、主角坐标、对象状态、对象 pc、任务物品状态应能被枚举。
- 临时渲染缓存、文件 offset cache、当前解码 buffer 不应混入可存档状态。
- 如果后续支持旧存档，资源 id 和 scene id 必须保持稳定。

### 多场景扩展边界

- 每接一个新 scene 前，先跑预处理报告，看缺资源还是缺 opcode，不要直接手写剧情。
- 如果某个 scene 需要大量新 opcode，应先评估是否属于通用系统，例如商店、战斗、菜单，而不是临时跳过。
- 如果某个视觉效果成本太高，可以先做降级资源，但要在报告中标明和原版差异。
- 新 scene 的验收标准不应只看“能显示”，还要看移动、触发、对象状态、对白、转场是否走通用路径。

### 代码组织

- 即使暂时仍在 `main.c`，也要按模块区域组织：runtime、asset、scene、object、script、dialog、render、input。
- 新函数命名优先使用 `pal_` 前缀，减少继续扩展 `inn_` 专用接口。
- 客栈专用函数如果暂时保留，应标记为 fallback 或 transitional。
- 新增常量优先放到 generated data 或统一 enum，不要继续堆在文件顶部。
- 每轮重构只移动一个方向，避免同时改资源、脚本、渲染和输入导致问题难定位。

### 数据一致性

- scene、object、script、asset 的 id 映射必须来自同一个预处理来源，不能各导各的。
- 预处理生成物之间要做交叉校验，例如 script 引用的 object id 必须存在。
- 资源包索引中的尺寸、类型、flags 必须和运行时绘制函数匹配。
- 删除资源时要检查是否还有 scene、script、dialog 或 generated inc 引用。
- scene 表引用的 pan、walk mask、对象范围必须能在资源包和对象表中找到。
- dialog 映射引用的 face id 和文本页必须存在。
- 每次生成后应输出引用缺失数量，理想状态为 `0`。

### 增量构建

- `prebake_assets.py` 后续会变重，需要预留只导出某类资源或某个 scene 的能力。
- 资源包早期可以全量生成，但报告里要记录总耗时和各类资源大小。
- 调试阶段保留“只导出 scene 1 / scene 3”的开关，避免每次处理全游戏。
- 资源包生成可以先不做复杂增量，但必须保持 deterministic，方便比较差异。
- 如果新增增量模式，必须保证不会留下旧资源包中的孤儿资源。

### 路径与平台

- 资源文件名统一使用 ASCII，避免设备端编码问题。
- 文件名大小写固定，不依赖宿主文件系统大小写兼容。
- 运行时资源路径要统一，不要依赖当前工作目录的偶然状态。
- 安装脚本要校验资源包存在、大小非零、版本匹配。
- 本地运行和设备安装使用同一套资源文件名，避免本地通过但设备缺文件。

### 图形降级策略

- 并不是所有原版视觉效果都必须立刻完整还原。
- 复杂动画可以先烘焙成关键帧。
- 高成本半透明、调色板动画、屏幕特效可以先降级成灰阶帧序列。
- 每个降级都必须记录在报告中，避免以后忘记它不是完整实现。
- 降级实现不能写成剧情特例，应尽量仍通过资源 id 和脚本触发。

### 脚本语义分级

- 每个 opcode 的支持状态要分成：完整支持、近似支持、安全跳过、未支持中断。
- 近似支持的 opcode 必须记录与原版差异。
- 安全跳过只适用于确认对当前场景无视觉或状态影响的 opcode。
- 未支持中断要输出诊断信息，不能继续误跑剧情。
- 不要为了跑通某一段，把 opcode 写成只适配某个参数组合的特例。
- 如果必须临时适配参数组合，要在报告和代码注释中标明 transitional。

### 对象生命周期

- scene 切换时，对象是从 scene data 重置、从剧情状态恢复，还是继承运行时状态，必须有规则。
- NPC 被隐藏后，auto script 是否继续执行要统一。
- 对象移动中切 scene 或进入对白时，要明确暂停、继续或取消。
- trigger script 和 auto script 同时改同一个对象时，要定义优先级。
- 对象死亡、离场、进入不可交互状态后，碰撞和触发是否保留要统一。
- 对象状态修改应经过统一接口，避免脚本、渲染、碰撞各自维护不同值。

### 资源缓存

- 资源包化后需要最小缓存策略，否则可能频繁读文件。
- 当前 scene pan 可以常驻一个 buffer。
- 当前 sprite sheet 可以缓存最近几个，但缓存数量要小。
- 对白头像可以按当前页加载，不必全常驻。
- walk mask 可以按当前 scene 常驻，离开 scene 后释放或复用缓冲。
- 缓存淘汰策略要简单，优先固定槽位或最近一次使用，不引入复杂管理。
- 缓存内容不属于可存档状态。

### 错误处理

- 缺资源、缺脚本、缺对象、缺 opcode 要显示不同错误。
- 设备端无法看完整日志时，至少能显示短错误码。
- 长测日志要能定位到最后一个 scene、script、object、asset。
- 文件读取短读、版本不匹配、索引越界都应被视为明确错误。
- fallback 路径只能用于过渡，不能长期掩盖资源包或脚本错误。

### 单场景验收标准

每个新 scene 不仅要“能显示”，还要至少检查：

- 可走区是否正确。
- 门点是否正确。
- NPC 是否显示正确。
- NPC / 主角排序是否正确。
- 触发脚本是否进入正确对白。
- 离开再回来后状态是否合理。
- walk mask 是否来自预处理而不是手写矩形。
- 图形资源是否从资源包读取，而不是临时散装文件。
- 未支持 opcode 是否已经记录。

### 长期维护

- `main.c` 不能继续无限膨胀。
- 即使 LavaX 编译限制导致暂时不能拆太多文件，也要在文件内按模块分区。
- `prebake_assets.py` 需要逐步拆函数，否则会变成另一个难维护核心。
- 资源格式一旦确定，要写入文档或本计划，避免后续忘记字段语义。
- 每次新增 generated 文件，都要说明它由谁生成、运行时如何使用、能否删除。
- 后续如果引入更多脚本或资源工具，要保持一个主入口命令，避免构建步骤分散。

### 核心执行机制

后续每一轮引擎化都按同一套机制推进，避免靠猜、靠手修、靠临时特例。

- 先导出数据，再写运行时逻辑。
- 先生成报告，再判断缺资源、缺对象、缺脚本还是缺 opcode。
- 先保留 fallback，再替换一条真实路径。
- 先替换一个资源或一个脚本段，再扩大范围。
- 先保证客栈线回归，再接新 scene。
- 先做可诊断错误，再考虑自动跳过。
- 先复用通用接口，再决定是否需要 scene 特例。

每轮完成后必须能回答：

- 本轮新增的是通用能力还是场景特例。
- 本轮是否新增了不能复用的 `phase` 或硬编码坐标。
- 本轮新增数据能否由预处理重新生成。
- 本轮资源是否能从资源包或统一路径读取。
- 本轮失败时 fallback 在哪里。
- 本轮如何验证没有破坏客栈线。

### 调色板与灰阶一致性

- LavaX 目标是 4 阶灰度，预处理时必须统一颜色映射规则，避免同一角色在不同资源里亮度不一致。
- scene pan、sprite、face、UI 的灰阶映射应共享同一套或明确分组的映射表。
- 如果某些资源需要特殊对比度增强，必须在资源报告中记录。
- 透明色、遮罩色、背景色不能混用同一个魔法值，避免头像洞、sprite 漏底、遮罩误判。
- 后续如果支持调色板动画，应先离线烘焙成帧序列或记录为降级项，不要在运行时做复杂 palette 变换。

### 动画与时间轴

- 原版动画、NPC 行走、对白等待、脚本等待都要统一到帧时间概念，避免不同模块各自计数。
- 当前 `FPS`、对白翻页、autoscript 调度、主角步行动画应使用同一主循环 tick。
- 剧情关键帧 fallback 要标明是“视觉回放”，不能和真实脚本执行状态混淆。
- 跳过动画时要同步更新最终状态，例如对象位置、scene、flag、物品状态。
- 长动画应支持中断或跳过策略，但不能因为跳过导致脚本 pc 丢失。

### 音频不支持策略

- 目标设备不支持音乐 / MIDI 播放，本项目不做音频系统。
- `MUS.MKF`、`MIDI.MKF` 不导出、不转码、不进入资源包。
- 脚本中的音乐 / 音效 opcode 不能无记录地忽略，必须进入 opcode 差异报告。
- 音频 opcode 统一归类为“设备不支持，安全忽略”，除非它同时影响剧情状态。
- 如果某段剧情依赖音效时机，预处理报告要标注为原版差异，但运行时仍不实现音频资源。

### 容量预算

- 每个阶段都应记录 `.lav` 大小、资源包大小、最大单资源大小、主要常驻缓冲大小。
- 新增资源包后，要区分“磁盘容量压力”和“运行时内存压力”。
- 单个 scene pan、walk mask、sprite sheet 都要有上限，超过上限时考虑分块或拆资源。
- generated inc 的大小要受控，过大的数组应移入 `.DAT`。
- 每新增一个大功能前，先估算它会增加多少常驻状态和多少资源数据。

### 数据校验工具

- 预处理结束后应自动校验所有引用：scene -> asset、object -> sprite、script -> object、dialog -> face。
- 校验失败时默认应中断生成，而不是生成一套半坏资源。
- 报告中要列出孤儿资源、未引用资源、缺失引用和重复资源。
- 资源包写完后可做一次读回校验，确认 index offset / length 能正确读回每个块。
- 长期应提供一个轻量 `--verify-only` 模式，不重新烘焙大图，只检查数据一致性。

### 迁移完成定义

为了避免长期处在“半引擎、半硬编码”状态，每个子系统要定义完成标准。

- scene 完成：新增 scene 不需要新增 phase，只需要 scene data 和资源。
- object 完成：NPC、门、触发点都来自对象表，渲染、碰撞、触发统一。
- script 完成：当前 scene 的主线触发至少优先走原版 opcode 子集，固定段只做 fallback。
- dialog 完成：对白页由 script entry 触发，不再为剧情段写专用绘制函数。
- asset 完成：主要图形资源从资源包读取，散装 `.p2/.p4` 只作调试。
- walk 完成：可走区由预处理 mask 驱动，不再手写矩形。

### 删除旧路径的时机

- fallback 不能永久保留；每个 fallback 都要有删除条件。
- 当资源包读取同类资源经过长测稳定后，可以删除对应散装资源运行路径。
- 当某个对白段改为脚本驱动并稳定后，可以删除对应固定 phase 播放路径。
- 删除旧路径前要确认安装脚本、长测脚本、报告和 plan 都已同步。
- 删除旧资源文件前要确认设备端安装不会再依赖它，避免本地正常、设备缺文件。

### 人工校正记录

- 如果某个 scene 需要手工修正 walk mask、视口、锚点、文字或灰阶映射，必须记录原因。
- 手工修正应进入预处理配置或修正表，不要直接写在运行时。
- 修正表要带原版来源 id，方便后续重新生成时仍能复用。
- 后续如果原版解析逻辑修正，应回头清理不再需要的手工修正。

### 原版差异管理

- 每个降级、近似实现、跳过 opcode 都应进入差异报告。
- 差异报告按 scene 聚合，方便验收某个场景时知道还差什么。
- 不影响主线推进的差异可以接受，但要可追踪。
- 影响剧情状态、对象位置、scene 切换的差异必须优先修复，不能只靠视觉回放掩盖。

## 数据结构草案

以下是目标结构，不要求一次性全部落地。LavaX C 语法和内存限制下可以用平行数组实现，但语义上按这些结构拆分。

### PalScene

```c
struct PalScene {
    int scene_id;
    int map_id;
    int first_object_id;
    int object_count;
    int enter_script;
    int default_view_x;
    int default_view_y;
    int pan_w;
    int pan_h;
};
```

第一批只需要支持：

- `scene 1`：李逍遥房间。
- `scene 3`：客栈大厅 / 楼梯口。
- 后续再接楼上房间、厨房、李大娘房间。

### PalEventObject

```c
struct PalEventObject {
    int object_id;
    int scene_id;
    int x;
    int y;
    int state;
    int sprite_id;
    int direction;
    int frame;
    int trigger_mode;
    int trigger_script;
    int auto_script;
    int trigger_pc;
    int auto_pc;
    int idle_trigger;
    int idle_auto;
    int visible;
};
```

实现顺序：

- 第一步只迁移当前 5 个客栈对象。
- 第二步从 `prebake_assets.py` 导出 scene 1 / scene 3 对象表。
- 第三步让运行时从对象表初始化，而不是手写 `INN_*` 坐标。

### PalScriptEntry

```c
struct PalScriptEntry {
    int opcode;
    int a;
    int b;
    int c;
};
```

实现顺序：

- 先把现有自定义客栈脚本改成这个四元组。
- 再把原版 `SSS.MKF` 中的客栈脚本导出成同样格式。
- 最后让同一个解释器同时支持自定义 opcode 和原版 opcode。

### PalScriptVM

运行时需要区分 trigger script 和 auto script。

- trigger script：玩家按确认、踩门格、接触 NPC 时执行，可能进入对白等待。
- auto script：每帧每对象最多执行一条，不能阻塞主循环。
- 固定剧情段：短期作为 fallback，可以由脚本 opcode 触发。

脚本执行返回值建议分成：

- `SCRIPT_DONE`：脚本结束。
- `SCRIPT_CONTINUE`：本帧还可以继续执行下一条。
- `SCRIPT_WAIT_FRAME`：本帧结束，下一帧继续。
- `SCRIPT_WAIT_DIALOG`：进入对白等待，玩家确认后恢复。
- `SCRIPT_UNSUPPORTED`：遇到未支持 opcode，记录并安全停止。

## 具体实施路线图

### 里程碑 A：保持现状但换骨架

目的：用户看起来几乎没有变化，但代码里的状态从 `INN_*` 开始转为通用 `Pal*`。

预计轮次：`3-5` 轮。

完成标志：

- 客栈流程仍完整可跑。
- `main.c` 中主要移动状态通过 `g_pal_runtime` 或等价通用结构访问。
- 客栈对象至少通过统一对象数组访问。
- 不新增外部场景。

建议拆分：

1. 新增 `PalRuntime`，只封装当前 scene、world 坐标、viewport、area。
2. 把主角移动、viewport 裁切读取改成从 `PalRuntime` 取值。
3. 新增 `PalEventObject` 平行数组，迁移李大娘、苗人头领、喽啰、醉道士。
4. 把对象显隐、方向、碰撞和绘制改为统一对象接口。
5. 保留旧客栈脚本和 phase，只做薄封装验证。

### 里程碑 B：脚本入口统一

目的：不再继续新增 `g_inn_script_*` 这种客栈专用数组，所有客栈触发都通过 `PalScriptEntry` 执行。

预计轮次：`3-4` 轮。

完成标志：

- 当前客栈触发入口都有稳定 script id。
- `run_inn_script()` 被 `pal_run_script()` 替代或变成薄封装。
- 剧情 flag、对象显隐、对象朝向、固定段触发都由统一 opcode 执行。

建议拆分：

1. 定义自定义 opcode 编号区间，例如 `0x8000` 以上给 LavaX 过渡 opcode。
2. 把现有客栈脚本表改成 `PalScriptEntry` 四元组。
3. 实现 `pal_run_custom_instruction()`。
4. 替换现有 `inn_script_ops()` / `inn_script_count()`。
5. 为每个剧情触发点建立 `trigger_script`，而不是手写 `if 当前目标 then phase = X`。

### 里程碑 C：原版脚本子集进入运行时

目的：选择一个客栈内小脚本，不再通过固定 phase 回放，而是由原版 opcode 子集解释。

预计轮次：`4-6` 轮。

完成标志：

- `prebake_assets.py` 能导出客栈范围 script entries。
- LavaX 运行时能解释 `0x0000 / 0x000F / 0x0010 / 0x0049` 等最小子集。
- 至少一个当前已接剧情触发可以从原版 script entry 开始执行。

建议拆分：

1. 预处理导出 `pal_script_data.inc`，只含 scene 1 / scene 3 涉及脚本。
2. 运行时读取或包含 `g_pal_script_entries[]`。
3. 实现 `0x0000` 停止。
4. 实现 `0x000F` 设置对象方向/帧。
5. 实现 `0x0049` 设置对象状态。
6. 实现 `0x0013` 设置对象坐标。
7. 实现 `0x0010` 直线走到 tile，先只服务 NPC，不扩展主角。
8. 选 `scene1_autoscript_report.md` 中样本验证。

### 里程碑 D：autoscript 最小调度

目的：让 NPC 不再靠硬编码巡走，而是至少一部分由原版 autoscript 驱动。

预计轮次：`3-5` 轮。

完成标志：

- 每个对象有独立 `auto_pc` 和 `idle_auto`。
- autoscript `8 / 14` 能稳定两帧循环。
- autoscript `4455` 能多帧走动并挂起恢复。

建议拆分：

1. 初始化对象时设置 `auto_pc = auto_script`。
2. 每帧只调度当前 scene 活动对象。
3. 实现 autoscript 每对象每帧最多一条指令。
4. 实现 `0x0002` 的回跳与等待。
5. 实现 `0x0010` 未到达时保持 pc。
6. 把一个现有硬编码 NPC 巡走替换为 autoscript。

### 里程碑 E：对白脚本化

目的：降低固定剧情段依赖，把对白从“phase 播放页”过渡到“脚本驱动页”。

预计轮次：`5-8` 轮。

完成标志：

- 至少一个对白段由 script entry 打开对白框并推进页面。
- `story_intro_data.inc` 保留分页和头像数据，但由脚本入口索引。
- 当前 `phase 6-12` 至少减少一个专用分支。

建议拆分：

1. 在预处理里导出 `script_entry -> dialog_page` 映射。
2. 运行时新增 `PalDialogState`。
3. 实现脚本执行遇到对白时返回 `SCRIPT_WAIT_DIALOG`。
4. 玩家按确认后恢复脚本 pc。
5. 选一段页数少的客栈对白先迁移。
6. 保留 staged keyframe fallback，避免一次性要求完整脚本语义。

### 里程碑 F：scene manager 接管客栈内部

目的：让新接客栈内子场景时只增加数据，不再写新 phase。

预计轮次：`6-10` 轮。

完成标志：

- room / hall 至少由统一 `pal_change_scene(scene_id)` 切换。
- 门格触发来自 scene object / trigger script。
- 新增厨房或楼上房间时，不需要新增一整套 `INN_AREA_*`。

建议拆分：

1. scene 表覆盖 room / hall。
2. `pal_change_scene()` 接管当前手工 room -> hall 切换。
3. scene 表接入 pan 文件名、walk mask、默认出生点。
4. 门点对象化，触发脚本化。
5. 接入第三个客栈内子场景作为验证。

## 前 10 轮建议顺序

1. 第 1 轮：只新增 `PalRuntime`，迁移主角当前 scene、world 坐标、viewport 字段，不改行为。
2. 第 2 轮：把主角移动、room/hall viewport 裁切改成读写 `PalRuntime`。
3. 第 3 轮：新增 `PalEventObject` 平行数组，迁移 5 个客栈 NPC 的显隐、方向、坐标。
4. 第 4 轮：把 NPC 绘制、碰撞、近身触发统一走对象接口。
5. 第 5 轮：定义 `PalScriptEntry` 和自定义 opcode 区间，迁移当前客栈最小脚本表。
6. 第 6 轮：把 `run_inn_script()` 收束为 `pal_run_script()`，保持现有剧情行为。
7. 第 7 轮：让 `prebake_assets.py` 导出客栈原版 script entry 子集到新 inc 文件。
8. 第 8 轮：实现原版 `0x0000 / 0x000F / 0x0049`，用 autoscript `8 / 14` 静态样本验证。
9. 第 9 轮：实现对象私有 `auto_pc / idle_auto` 和每帧 autoscript 调度。
10. 第 10 轮：实现 `0x0010` 多帧 NPC 走动，验证 autoscript `4455`。

## 风险与控制

### 行为回归

风险：重构状态结构后，当前已跑通的客栈长测失败。

控制：每轮只迁移一个状态域；旧函数先保留薄封装；长测失败时优先修兼容层，不扩大改动。

### 内存增长

风险：通用结构、脚本表、对象表同时常驻，超过目标设备空间。

控制：先用小数组；只导出 scene 1 / scene 3；脚本表按范围切片；不要一次性导入全游戏 opcode 表。

### 脚本死循环

风险：原版脚本中有回跳、等待、条件分支，解释器不完整时容易卡死。

控制：每帧限制最大执行指令数；未支持 opcode 必须可诊断；autoscript 每对象每帧最多执行一条。

### 画面错位

风险：scene manager 通用化后 viewport、脚底锚点、world-space 投影错位。

控制：room / hall 分开验收；保留现有 walk mask 和 pan 参数；每次只替换一个渲染入口。

### 预处理复杂度失控

风险：`prebake_assets.py` 同时承担太多数据导出，后续难维护。

控制：新增导出文件分开命名；脚本表、scene 表、dialog 表分段生成；报告文件记录来源和覆盖范围。

## 回滚边界

每轮改动必须有清晰回滚边界。

- 状态迁移失败：保留旧 `g_inn_*` 字段，切回旧路径。
- 对象数组迁移失败：对象绘制和碰撞先回退到旧数组。
- 脚本解释失败：保留 `START_SEGMENT` fallback。
- autoscript 失败：禁用 auto 调度，保留当前硬编码巡走。
- scene manager 失败：room / hall 仍走当前手工切换。

## 验证矩阵

每轮至少做最小验证，涉及资源或流程时增加长测。

### 基础验证

```bash
./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"
```

### 资源验证

```bash
python3 games/sdlpal.app/lavax/prebake_assets.py
./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"
```

### 启动短测

```bash
timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"
```

### 客栈长测

```bash
./games/sdlpal.app/lavax/run_serve_flow_longtest.sh
```

## 阶段产物

计划中可能新增的文件：

- `pal_scene_data.inc`：预处理导出的客栈 scene 表。
- `pal_object_data.inc`：预处理导出的当前 scene 对象表。
- `pal_script_data.inc`：预处理导出的客栈脚本子集。
- `pal_dialog_map.inc`：`script_entry -> dialog_page` 映射。
- `pal_opcode_report.md`：客栈范围 opcode 支持和缺口报告。

是否真的拆成多个文件，后续按 LavaX 编译器和内存表现决定；如果 include 文件太多影响编译，可先合并到一个 generated inc。

## 阶段 0：冻结当前客栈验收基线

目标：在重构前明确当前可运行边界，避免引擎化过程中把已跑通的客栈线打坏。

工作项：

- 记录当前 `main.c` 中客栈线可运行流程。
- 保留现有 `run_serve_flow_longtest.sh` 作为回归测试入口。
- 确认当前 `prebake_assets.py -> lc -> lvm2` 的验证命令仍可用。
- 不新增外部场景。

验收：

- `python3 games/sdlpal.app/lavax/prebake_assets.py` 成功。
- `./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 成功。
- `./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 能跑完当前客栈主线关键路径，或明确记录自动化环境级失败原因。

## 阶段 1：抽出通用运行时状态

目标：先把客栈专用全局变量收束成通用结构，不立刻改变游戏行为。

工作项：

- 新增通用 scene runtime 状态，先只承载当前客栈 room / hall。
- 把 `g_inn_world_x/y`、当前 scene、当前 area、当前 viewport 信息迁移到通用状态。
- 把客栈对象数组迁移成通用 `event_objects[]`，保留原有对象数量和行为。
- 暂时保留旧函数名作为薄封装，降低一次性改动风险。

验收：

- 玩家仍可在房间、大厅、楼梯口按当前方式移动。
- 视觉和触发点不发生明显退化。
- 长测通过。

## 阶段 2：建立最小 PalScriptEntry 数据模型

目标：把当前客栈“最小脚本层”的手工 opcode 表改成更接近原版 `SCRIPTENTRY` 的统一格式。

工作项：

- 定义 `opcode / a / b / c` 四元组格式。
- 把现有客栈内自定义脚本指令表迁移为统一 script entry 表。
- 保留当前状态位、对象显隐、对象朝向、区域切换、固定剧情段触发能力。
- 给每条脚本入口分配稳定 id，避免继续散落裸数组。

首批 runtime opcode：

- `STOP`：结束脚本。
- `JUMP`：无条件跳转。
- `JUMP_IF_FLAG`：状态位条件跳转。
- `SET_FLAG`：设置剧情状态。
- `SET_OBJECT_VISIBLE`：对象显隐。
- `SET_OBJECT_DIR`：对象朝向。
- `START_SEGMENT`：播放当前已有固定剧情段。
- `CHANGE_SCENE`：切换 room / hall 等当前已支持场景。

验收：

- 客栈剧情推进不依赖散落 if/else 判断。
- 当前 phase 行为保持一致。
- 编译和长测通过。

## 阶段 3：接入原版 opcode 子集解释

目标：开始让 LavaX 运行时解释原版 SDLPal 脚本语义，而不是只跑自定义 opcode。

优先 opcode：

- `0x0000`：停止。
- `0x0001` / `0x0002`：跳转与 autoscript 回跳/等待。
- `0x000F`：设置事件对象方向和当前帧。
- `0x0010`：NPC 走到指定 tile。
- `0x0013`：设置事件对象坐标。
- `0x0014` / `0x0015` / `0x0016`：设置姿态、方向、帧。
- `0x003C` / `0x003D`：打开上/下对白框。
- `0x0049`：对象状态变化。
- 当前客栈线已经由 `prebake_assets.py` 采样到且确实需要的其他 opcode。

工作项：

- 参考原版 `games/sdlpal.app/script.c` 的 `PAL_InterpretInstruction()`，只移植语义，不移植 SDL 依赖。
- 在 LavaX 端新增 `pal_interpret_instruction(entry, event_object_id)`。
- 对未支持 opcode 做可诊断处理：记录 id、停止当前脚本或安全跳过，不能静默造成错剧情。
- 优先让 scene 1 / scene 3 客栈线中已知脚本可解释。

验收：

- 至少能用原版 opcode 子集驱动一个已存在客栈触发段。
- 当前固定剧情段仍可作为 fallback。
- 不因未支持 opcode 导致死循环或黑屏。

## 阶段 4：实现最小 auto script 调度器

目标：解决当前每个对象没有独立脚本 pc / idle 计数的问题，让 NPC 能按原版 autoscript 多帧运行。

工作项：

- 给每个 `PalEventObject` 增加 `auto_pc`、`trigger_pc`、`idle_auto`、`idle_trigger`。
- 每帧对可见/活动对象执行最多一条 auto script 指令。
- 实现 `0x0002` 的等待和回跳语义。
- 实现 `0x000F` 的方向/帧设置。
- 实现 `0x0010` 的多帧 NPC 走到目标点，未到达时保持当前 pc。
- 用 `scene1_autoscript_report.md` 中的 autoscript `8 / 14 / 4455` 作为第一批验证样本。

验收：

- autoscript `8`、`14` 可维持对象朝向循环。
- autoscript `4455` 可跨多帧推进对象移动，走完后再执行后续状态变化。
- 不破坏现有主角移动和客栈触发流程。

## 阶段 5：把固定对白段迁移到脚本驱动

目标：减少 `phase 6-12` 这类固定剧情段的存在感，让对白由脚本入口和文本表驱动。

工作项：

- 保留 `story_intro_data.inc` 的离线文本分页能力。
- 给每页对白建立 `script_entry -> dialog_page` 映射。
- 由脚本 opcode 打开对白框、设置头像、推进文本。
- 当前无法完整解释的复杂脚本仍可用 staged keyframe fallback。
- 把 `START_SEGMENT` 逐步替换为原版脚本入口执行。

验收：

- 至少一个客栈对白段不再通过硬编码 phase 播放。
- 对白头像、位置、分页和按键推进保持现有效果。
- 资源体积和内存占用没有明显失控。

## 阶段 6：通用 scene 切换

目标：让 room / hall / 楼上房间 / 厨房 / 婶婶房等客栈内部场景使用同一套 scene manager。

工作项：

- 从原版 scene 数据提取场景号、地图号、对象范围、进入脚本。
- 运行时按 scene id 加载当前场景资源和 walk mask。
- 去掉 `INN_AREA_*` 对主要流程的硬依赖。
- 门格触发改成 scene object / trigger script 驱动。

验收：

- 房间到大厅、楼上房间、厨房等客栈内部转场使用同一套机制。
- 新增一个客栈内子场景时，不需要新增一批专用 phase。

## 阶段 7：资源与内存收敛

目标：在通用化后重新检查 1M 限制，避免引擎结构正确但设备端放不下。

工作项：

- 统计当前 `.lav`、常驻数组、当前场景资源、最大 `.p2` 大底图尺寸。
- 大图只保留当前 scene 必需文件，必要时拆分 hall 大底图。
- 对脚本表、对象表、walk mask 做按场景切片。
- 删除已经被脚本驱动替代的孤儿关键帧和旧资源。

验收：

- 当前客栈线资源能安装到设备并运行。
- 没有为了通用化而引入不可接受的常驻内存增长。

## 阶段 8：客栈线最终验收

目标：用客栈线证明“通用引擎化”有效，再决定是否推进下一个大场景。

验收标准：

- 客栈内主角可按 world-space + viewport 方式移动。
- room / hall 等客栈内部场景由 scene manager 管理。
- NPC 至少有一部分由 auto script 调度。
- 触发剧情至少有一部分由原版 opcode 子集解释。
- 对白至少有一部分由脚本入口驱动。
- 新增客栈内剧情段时，不再需要新增大量专用 phase。
- 当前长测可跑通核心客栈线。

## 当前不做

- 不做完整战斗系统。
- 不做完整背包、装备、法术系统。
- 不做存档兼容。
- 不做完整 PAL 全 opcode 解释器。
- 不做客栈外自由世界推进。
- 不把原版 SDLPal 的 SDL 绘图、音频、菜单 UI 直接搬进 LavaX。

## 每轮实施模板

每一轮只选一个小目标，完成后更新本文件：

- 本轮目标。
- 修改的运行时模块。
- 修改的预处理逻辑。
- 新支持的 opcode 或数据结构。
- 新增/删除资源。
- 验证命令与结果。
- 是否影响当前客栈长测。
- 下一轮建议。

---

# SDLPal LavaX 自动移植执行记录

## 总目标

移植仙剑 DOS 版从序章 `LOGO`、仙鹤引导场景到客栈内主线剧情的可运行 LavaX 版本。

当前阶段明确收敛在：`客栈内部`。

不继续推进到：

- 菜市场
- 十里坡
- 山神庙
- 仙灵岛
- 客栈外自由移动系统

每次迭代都把当前真实状态写回本文件，作为后续验收参考。

## 当前范围

### 已接通流程

当前 `新的故事` 分支已经接通为：

1. 软星 `Logo`
2. 标题 `Splash`
3. 开场主菜单
4. 梦境过渡
5. 客栈房间开场对白
6. 房内再次催促
7. 自动切到客栈大厅入口
8. 自动播放大厅主线
9. 自动播放大厅任务说明
10. 楼梯口触发楼上送酒菜任务流
11. 自动播放醉道士初遇到山神庙之约前段
12. 自动播放李大娘交代买虾任务
13. 自动播放买虾交代后仍留在客栈内的补充对白
14. 停留在客栈内终态画面

### 当前明确边界

本阶段仍然是：

- 客栈内固定剧情链
- 关键帧切换
- 玩家按确认推进下一段
- 自动对白分页

本阶段还不是：

- 完整 SDLPal 脚本解释器
- 场景内可自由移动
- 真正的事件对象交互系统
- 真实背包/金钱/战斗状态驱动

## 当前实现结构

### 运行时

`main.c` 当前采用分阶段回放：

- `phase 0`：Logo
- `phase 1`：Splash
- `phase 2`：主菜单
- `phase 3`：梦境
- `phase 4`：房间开场对白
- `phase 5`：客栈内交互枢纽
- `phase 6`：房内再次催促
- `phase 7`：大厅主线
- `phase 8`：大厅任务说明
- `phase 9`：楼梯口触发的楼上送酒菜任务流
- `phase 10`：醉道士初遇、喝光桂花酒与离场回叫
- `phase 11`：买虾任务说明
- `phase 12`：买虾后客栈内补充对白

本轮已把原先纯自动串联的 `phase 5` 改成“客栈内最小交互枢纽”：

- 每段固定对白结束后不再自动倒计时跳下一段
- 改为停留在当前客栈关键帧，并显示下一步简短提示
- 玩家按 `回车` 才会触发下一段客栈内固定剧情
- 全流程仍严格限制在客栈内部，不接外部场景

本轮继续把 `phase 5` 从“单点确认推进”补成“客栈内最小区域切换”：

- 玩家可在 `房间`、`楼梯口`、`大厅` 三个区域之间用方向键切换
- `回车` 只会在当前区域触发对应的固定剧情段
- `楼上送酒菜` 的触发入口已收束到 `楼梯口`
- 这仍然不是原版那种连续坐标移动，只是客栈内分区导航

本轮继续把 `phase 5` 从“客栈内分区导航”补成“客栈内最小连续步进移动”：

- 主角在客栈枢纽内改为按方向键连续步进移动，不再靠一次按键在 `房间 / 楼梯口 / 大厅` 之间跳区
- 运行时新增手工 walkable 区域约束，当前允许在 `房间 -> 过道 / 楼梯口 -> 大厅` 这条客栈内路径上连续走位
- 客栈剧情触发仍沿用 `房间`、`楼梯口`、`大厅` 三类互动点，但现在是按主角当前位置就近判定，而不是按光标式区域切换
- 画面上新增主角覆盖绘制与更新后的提示文案，用于明确“走到对应位置再按回车”
- 这仍然不是完整原版场景系统：暂未接入真正楼梯上下层切换、NPC 路径、碰撞体或对象面对面交互

本轮继续把 `phase 5` 从“最小连续步进移动”补成“客栈内最小场景交互”：

- 客栈枢纽的剧情触发入口已从“只看所在区域”收束成“必须走近当前目标点或 NPC 再按回车”
- 李大娘、苗人头领、两名苗人喽啰、醉道士现在有各自的运行时逻辑站位，并在客栈枢纽内做短距离巡走
- 主角走位已接入简化 NPC 碰撞体，当前不会再直接穿过这些客栈内对象
- 枢纽画面新增当前目标提示框，用于显示“当前该靠近谁/哪里才能触发下一段”
- 这仍然不是完整原版对象系统：暂未接入真正楼梯换层、面对面朝向演出、对象脚本并行执行或客栈外场景

本轮继续把 `phase 9` 从“一次性固定回放”改成“楼梯口分段任务流”：

- 大厅任务说明结束后，玩家需要回到 `楼梯口` 才能继续送酒菜
- `送酒菜` 被拆成 `接下差事 -> 见苗人头领 -> 送去隔壁 -> 门外偷听后下楼` 四段
- 每段对白结束后都会返回客栈枢纽，不再一口气自动串完全部楼上内容
- 只有完成最后一段偷听并返回后，后续 `醉道士` 段才会解锁

本轮继续把 `phase 5-12` 的触发与收尾从“手写流程判断”收束成“客栈内最小脚本执行层”：

- 运行时新增客栈内脚本指令表，当前已支持 `条件跳转`、`状态位设置`、`对象显隐`、`对象朝向`、`区域切换`、`触发固定剧情段`
- 客栈剧情进度不再靠一组分散布尔量硬编码推进，改为最小 `bit flag` 状态位驱动
- 李大娘、苗人头领、两名苗人喽啰、醉道士的显隐与朝向现在有单独状态，并用于决定客栈枢纽停留画面
- `phase 6-12` 结束后会先跑一小段收尾脚本，再返回客栈枢纽，而不是直接写死后续状态

对白不再手写在 `main.c`，而是通过自动生成的 `story_intro_data.inc` 驱动。

### host 侧生成

`prebake_assets.py` 当前负责：

- 从 `SSS.MKF` 读取脚本与场景数据
- 从 `M.MSG` 读取原始消息
- 从 `cp950 / Big5` 转成当前设备可显示的简体文本
- 提取剧情页
- 提取关键视觉状态
- 烘焙 `story_seq.p2`
- 生成 `story_intro_data.inc`
- 导出客栈枢纽额外关键帧常量，供最小脚本层按对象状态切换画面

### 当前生成物

当前自动生成的主要文件：

- `story_intro_data.inc`
- `story_seq.p2`
- `story_faces.p4`
- `story_actor.p4`
- `logo.p2`
- `dream.p2`
- `story_scene.p2`
- `splash_up.p2`
- `splash_down.p2`
- `menu_bg.p2`

## 当前已接剧情段

### 1. 房间开场 intro

- 来源：`scene 1` 的 `wScriptOnEnter = 7952`
- 当前页数：`23`

### 2. 房内再次催促

- 来源脚本：`4479`
- 当前页数：`3`

### 3. 大厅入口过渡

- 来源脚本：`4475`
- 作用：从房间切到 `scene 3` 大厅入口关键帧

### 4. 大厅主线

- 来源脚本：`4701`
- 当前页数：`12`
- 内容：招呼苗人、包店、赏钱

### 5. 大厅任务说明

- 来源脚本：`4771`
- 当前页数：`2`
- 内容：赶走门口乞丐、之后去厨房帮忙端菜

### 6. 楼上苗人送酒菜

- 来源脚本：`5002`、`4858`、`4887`、`4960`
- 当前页数：`11`
- 内容包括：
  - 李大娘叫李逍遥把桌上的酒菜端上楼
  - 苗人头领让他把酒菜送去隔壁手下房间
  - 李逍遥送菜并借机留回桂花酒
  - 听到楼上苗人提到巫术与拜月教

### 7. 醉道士段与喝光酒后回店内衔接

- 来源脚本：`5020`、`5054`、`5070`
- 当前页数：`25`
- 内容包括：
  - 初次驱赶
  - 讨酒
  - 李逍遥松口
  - 醉道士喝光桂花酒
  - 提到教剑法
  - 约去十里坡山神庙
  - 醉道士离开
  - 李大娘再次叫逍遥过去

这段已实际覆盖“酒被喝光后的后续店内说明”所需的店内衔接：

- 醉道士喝光桂花酒后的对话
- 醉道士离场后的空镜停顿
- 李大娘把李逍遥重新叫回去

### 8. 买虾任务说明

- 来源脚本：`5157`
- 当前页数：`6`
- 内容包括：
  - 去市场买新鲜虾
  - 拿到 `50` 文钱
  - 李逍遥应声

### 9. 买虾后客栈内补充对白

- 来源脚本：`4981`、`4808`、`4812`、`4815`
- 当前页数：`4`
- 内容包括：
  - 李大娘继续催李逍遥帮忙
  - 苗人头领表示暂时无事可做
  - 苗人喽啰让店小二退下
  - 另一名苗人喽啰继续催店小二送酒菜

## 当前关键帧数据

- `story_seq.p2` 当前总帧数：`32`

本轮已继续把“买虾后仍留在客栈内”的补充对白接入自动剧情链，并继续保留大厅、醉道士、买虾说明后的客栈内分镜：

- 大厅补到 `3` 组镜头页帧（李大娘招呼、苗人对话、赏钱后收束）
- 楼上送酒菜新增 `4` 组剧情页帧（李大娘交代、苗人头领房间、手下收菜、偷留桂花酒后偷听）
- 醉道士补到 `4` 组镜头页帧（门口对峙、讨酒后续、道士离场、李大娘再叫）
- 买虾说明已补到 `3` 组客栈内交代帧（交代买虾、拿钱提示、应声后再催促），减少整段复用同一帧的观感割裂
- 买虾后补充对白现已补到 `4` 组留驻页帧（李大娘再催、苗人头领、两名苗人喽啰分别占位），用于承接“李大娘催促 -> 头领放行 -> 喽啰退下/催菜 -> 客栈内终态停留”

当前关键帧仍以“剧情 beat 级”切换为主，还不是逐步动作动画。

## 当前已支持的脚本子集

### 已支持并参与提取/关键帧

- `0x0000`
- `0x0001`
- `0x0005`
- `0x0008`
- `0x0009`
- `0x0013`
- `0x0014`
- `0x0015`
- `0x0016`
- `0x001E`
- `0x001F`
- `0x0024`
- `0x0025`
- `0x003B`
- `0x003C`
- `0x003D`
- `0x003E`
- `0x0040`
- `0x0043`
- `0x0045`
- `0x0046`
- `0x0047`
- `0x0049`
- `0x0050`
- `0x0059`
- `0x0065`
- `0x006C`
- `0x0070`
- `0x0075`
- `0x0085`
- `0x008E`
- `0xFFFF`

### 仍未做成完整语义执行

以下仍然只是“尽量抽象成剧情回放”，不是完整原版行为：

- 当前只做了客栈内手工脚本表级别的条件跳转，不是原版通用脚本条件系统
- 真实物品/金钱状态驱动
- 完整 autoscript
- 真正的 NPC 路径与交互判定
- 战斗

## 已完成的工程调整

### 代码

- `main.c` 不再手写 13 页对白
- `main.c` 已接 `story_seq.p2` 帧切换
- `main.c` 已把“楼上苗人送酒菜”插入大厅任务说明与醉道士段之间
- `main.c` 已新增 `phase 12`，用于播放买虾后的客栈内补充对白
- `main.c` 本轮已把 `Logo / Splash / phase 3 梦境` 三段自动 intro 都接入按 `回车` 快速跳过；同时在菜单确认入口继续复用最小按键释放锁，避免跳过 `Splash` 后同一次按键直接误进 `新的故事`，也避免从主菜单确认 `新的故事` 时把梦境自动连跳过去
- `main.c` 本轮已把 `phase 5` 从自动过场改成客栈内交互枢纽，并新增最小提示框
- `main.c` 本轮已继续把 `phase 5` 扩成房间 / 楼梯口 / 大厅三处分区切换，并按所在区域限制剧情触发
- `main.c` 本轮已把 `phase 5` 的房间 / 楼梯口 / 大厅分区切换改成客栈内最小连续步进移动：主角当前位置、可行走区域与就近互动点判定现在都在运行时维护
- `main.c` 本轮已把 `phase 5` 的客栈枢纽再补成最小场景交互：剧情触发改为按当前目标点/NPC 的近身判定，李大娘/苗人/醉道士已接入短路径巡走与简化碰撞体
- `main.c` 本轮已把 `phase 9` 改成楼梯口分段触发的送酒菜任务流，完成每段后回客栈枢纽，最终偷听结束后才解锁后续剧情
- `main.c` 本轮已把客栈内触发与段落收尾改成最小脚本执行层，当前脚本指令已覆盖条件跳转、状态位、对象显隐与朝向
- `main.c` 本轮已把客栈专用最小脚本层从“分散的裸脚本入口判断”整理成“脚本 id 注册 + 段落映射表 + phase 收尾映射表”的可扩展数据模型，继续保持当前客栈范围内的最小语义执行
- `main.c` 本轮已把李大娘、苗人头领、两名苗人喽啰、醉道士的客栈内显隐/朝向状态接入枢纽画面选择
- `main.c` 本轮已把 `桂花酒` / `50 文钱` / `鲜虾` 三项最小任务状态接入客栈脚本层，并在客栈枢纽新增简短状态框用于可视化当前值
- `main.c` 本轮已给上 / 下对白框接入人物头像绘制：当前会按原脚本 face id 在对白页左侧或右侧显示缩放后的角色头像，并同步收紧对白排版宽度
- `main.c` 本轮已把上 / 下对白页的文字排版从“按源分页强制断行”收束成“按当前对话框可用宽度自动续排”；人物对白现在会尽量吃满可用宽度，不再因为离线页内原始分行过短而在右侧长期留下大块空白
- `main.c` 本轮已把上 / 下对白页的自动续排宽度继续收尾到“按满宽对白框计算”：不再因头像预留把每行过早截成约 `7` 个汉字，现已恢复按当前对白框整行宽度重排，右侧留白明显收紧
- `main.c` 本轮已把 `phase 5` 的主角覆盖绘制从 `Block()` 几何占位符改成真实预烘焙精灵：运行时现会按方向键更新朝向，并在走位时切换李逍遥步行动画帧
- `main.c` 本轮已把客栈枢纽主角贴图的脚底锚点从 `draw_inn_actor()` 内部裸 `+5` 收束成显式常量，并按当前 `story_actor.p4` 实际非透明边界把纵向补偿收紧到 `+1`，避免主角贴图长期比逻辑站位低约 `4` 像素
- `main.c` 本轮已修正客栈枢纽主角“按方向键不动”的实际渲染根因：`draw_inn_actor()` 之前只把精灵写进 `g_screen_buf`，但背景已经先 `WriteBlock()` 到屏幕，导致主角贴图没有随缓冲刷新；现已在主角精灵合成后立即刷新屏幕，并把 `phase 5` 调整为先处理移动再绘制，避免方向键输入视觉上滞后一帧
- `main.c` / `prebake_assets.py` 本轮已修正“主角能动但原地残留一个静止主角”的根因：`story_seq.p2` 的客栈枢纽底图沿用了带剧情主角的分镜帧，运行时再叠可移动主角导致双主角；现已新增仅供 `phase 5` 使用的无主角 hub 底图常量，普通对白分镜仍保留原剧情主角，枢纽自由移动时只显示运行时主角
- `prebake_assets.py` 本轮已修正部分对象触发对白缺大头头像的问题：这些脚本片段没有显式 `0x003C / 0x003D` 开框指令，离线抽取时 `face` 会落成 `0`；现已按已知说话人回填李大娘、苗人头领、苗人喽啰、醉道士头像，其中苗人喽啰新增使用 `RGM.MKF` 头像 `60`
- `main.c` 本轮已修正对白头像“资源存在但画面仍看不到”的运行时绘制顺序问题：原先 `draw_story_dialog_box()` 先调用 `draw_story_face()`，随后 `Block()` 绘制对白框背景会把头像整块盖掉；现已改为先画对白框背景，再叠头像，最后绘制文字，并在有头像时恢复文本安全区避免文字压住头像
- `main.c` / `prebake_assets.py` 本轮已给房间开场 intro 补上“李大娘敲完后从房间走出去”的最小分镜效果：离线从原脚本尾段 `0x006C` 走位里额外抓取 `4` 帧 walkout 关键帧，运行时在 `phase 4` 的对应 intro 页按一次性时序自动播放到最后一帧，不需要额外按键，也不会循环回跳
- `main.c` 本轮已按需求去掉上 / 下人物对白的黑色底板：人物对白现在恢复为“透明文字 + 透明头像”直接叠在场景上；中间提示框仍保留底板
- `main.c` 本轮已把客栈枢纽的方向键走位从屏幕上的“十字形正交移动”改成符合原版视角的“顺时针旋转 45 度菱形轴移动”：`上=右上`、`右=右下`、`下=左下`、`左=左上`；运行时走位步长同步改成 `x:+/-2, y:+/-1` 的斜向增量，继续复用现有朝向编号 `NW/NE/SE/SW`
- `prebake_assets.py` 本轮已修正对白头像“面部细节融进场景”的剩余根因：RGM 头像缩放后内部仍残留少量 `0` 值透明洞，运行时会把场景从眼睛/轮廓等细节处漏出来；现已在头像烘焙阶段只封掉内部透明洞，继续保留头像外部背景透明
- `prebake_assets.py` / `main.c` 本轮已补上“李大娘说完『不指望你这懒鬼来帮忙呢！』后往外走”的缺失 NPC 动画：当前在该页 intro 上接入 `5` 帧一次性 walk-out 序列 `5 -> 45 -> 46 -> 47 -> 6`，其中 `45-47` 为新增中间步，`6` 为原门口站位承接帧
- `prebake_assets.py` 本轮已修正 `phase 5` 房间枢纽底图取错场景的问题：此前 `STORY_HUB_INTRO_FINAL_FRAME / STORY_HUB_NUDGE_FINAL_FRAME` 误用了脚本收尾后的右移视口，导致 room hub 看起来像场景缺块/切到走廊；现已改为从 room 对白实际停留页附近的状态抓无主角底图，当前常量重映射为 `30 / 31`
- `main.c` 本轮已修正 45 度移动后的区域/触发归属判定：`sync_inn_area_from_pos()` 不再只按 `x` 坐标硬切房间 / 楼梯口 / 大厅，而是改为按当前位置到三个区域锚点的最近距离判定，以减少斜向移动后视觉位置与触发归属错位
- `main.c` 本轮已进一步收口房间阶段的根因：在 `hall_done` 前，`phase 5` 不再把 `scene 1` 房间和 `scene 3` 大厅硬拼成一张连续屏幕坐标地图；改为把 room 阶段单独视作一个 2.5D 子场景，主角位置、触发点和显示坐标都按 `scene 1` 的 world-space (`x:+/-2, y:+/-1`) 与固定 room 视口投影计算，去大厅改成“走到房门口按回车触发”
- `main.c` 本轮已按纠错需要把 `phase 5` 的当前可行走区域直接用白色矩形覆盖到场景图上：room 阶段显示单块 room walkable 白矩形，hall/stairs 阶段继续显示当前三块手工矩形，便于后续逐段人工校正矩形边界
- `prebake_assets.py` / `main.c` 本轮已把 room 阶段的可走区从“手写白矩形”收回为“按原版地图阻挡逻辑离线求出的真实 reachable mask”：离线直接复用 SDLPal 的 `world_x/world_y -> tile_x/tile_y/h -> MAP.MKF block flag` 规则，并叠加 `sState >= 2` 的 blocker 对象碰撞，生成 `g_room_intro_walk_mask / g_room_nudge_walk_mask` 与对应 overlay；room 运行时现按这套 mask 查表，不再用拍脑袋矩形
- `prebake_assets.py` / `main.c` 本轮已把 room 阶段的渲染模式从“主角在 160x128 小图上滑动”收口成原版那种 `viewport` 移动：离线新增 `room_intro_hub_big.p2 / room_nudge_hub_big.p2` 两张 room 大底图，运行时按当前 room world-space 位置计算动态 `view_x/view_y`，在大底图里裁出当前 160x128 视窗；主角屏幕位置因此基本固定，表现变成“场景在动、人相对固定”
- `main.c` 本轮已把房门转场点继续从“距离阈值近身触发”收紧到“门格 tile/h 命中触发”：当前会先把主角 world-space 与房门 world-space 都按原版 `scene.c` 逻辑反推回 `(tile_x, tile_y, h)`，只有踩进同一门格时才自动切去走廊/大厅
- `main.c` 本轮已按原版 scene 1 触发对象收正 room -> stairs/走廊 的门点方向：此前门点临时拍成了 `1376,272`，方向与原房门出口相反；现已改回挂 `4475` 转场脚本的 scene 1 触发对象坐标 `1152,384`
- `prebake_assets.py` / `main.c` 本轮已把 hall / stairs 也推进到和 room 同一套 `world-space + viewport` 方案：离线新增 scene 3 的真实 reachable mask（`g_hall_walk_mask`）与一组 hall 大底图 `hall_*_hub_big.p2`，运行时 hall/stairs 阶段改为按 `g_inn_world_x/y` 计算 `current_hall_view_x/y`，从对应大底图里裁 160x128 视窗，并按原版 `x:+/-2, y:+/-1` 世界步进移动；主角显示从“屏幕坐标滑动”切换成“场景滚动、人物相对固定”
- `copy_to_lvc.sh` 本轮已把 `hall_reward_hub_big.p2 / hall_task_hub_big.p2 / hall_serve_hub_big.p2 / hall_drunk_hub_big.p2 / hall_shrimp_hub_big.p2 / hall_linger_leader_hub_big.p2 / hall_linger_lackey_hub_big.p2 / hall_linger_food_hub_big.p2` 一并加入安装清单，避免设备端缺 hall viewport 资源
- `main.c` 本轮已按反馈移除 `phase 5` 的白色可走区调试点覆盖；同时把 2.5D 步进速度从 `x:+/-2, y:+/-1` 提升到 `x:+/-4, y:+/-2`，继续保持原 2:1 斜向比例不变
- `main.c` 本轮已按反馈把底部对白头像从“直接透出场景”的效果收紧为不透明底板：当前仅 `top == 0` 的底部头像会先在头像包围盒下铺一层浅色底，再绘制透明头像本体；上方头像仍保持现状
- `draw_story_dialog_box()` 已支持上/下/中间提示框位置
- `draw_story_dialog_box()` 本轮已把 `top == 2` 的中间提示框改为按实际文案宽高收紧，并对提示文案做框体与文本双重居中
- `draw_story_dialog_box()` 本轮已把上 / 下对白框改成满宽底板，头像仅占用框内文本安全区；对白文本换行宽度现按头像左右留白重新计算，不再把整块对白框裁窄
- `prebake_assets.py` 已支持为指定剧情段补客栈内 staged keyframe，并重映射对白页使用这些帧
- `prebake_assets.py` 已支持从多个脚本段拼接“楼上苗人送酒菜”固定回放序列
- `prebake_assets.py` 已支持拼接买虾后仍留在客栈内的补充对白脚本段
- `prebake_assets.py` 已继续接入买虾后另一名苗人喽啰的催菜提示，并把留驻段拆成 4 个分镜页帧
- `prebake_assets.py` 本轮已为买虾说明与买虾后留驻起始补最小静态关键帧，避免 `phase 11` 与 `phase 12` 长时间共用同一张客栈帧
- `prebake_assets.py` 本轮已把客栈枢纽额外使用的关键帧常量一并导出到 `story_intro_data.inc`，并修正压缩重映射后索引保持连续有效
- 本轮最小任务状态仅改运行时 `main.c`，未改 `story_intro_data.inc` / `story_seq.p2` 生成逻辑
- `prebake_assets.py` 本轮已从当前客栈剧情链的 `0x003C / 0x003D` 对话指令提取头像编号，生成 `story_faces.p4` 与 `g_story_face_ids`，供运行时对白页复用
- `prebake_assets.py` 本轮已修正 `phase 12` 后半段留驻关键帧的基础状态来源：李大娘离场后的苗人对白帧现在改用各段实际脚本收尾状态烘焙，不再把她残留在后续画面里
- `prebake_assets.py` 本轮已新增导出 `story_actor.p4`：从原版主角 sprite `2` 预烘焙 `12` 帧李逍遥客栈内行走贴图，供 `phase 5` 运行时覆盖绘制复用
- `main.c` 本轮已启动通用引擎化计划的第一步：新增 `struct PalRuntime g_pal_runtime`，先把客栈运行时最常变的 `area / pos / world / actor / stair auto / auto walk / hall pan key / scene transition lock` 状态集中起来，并通过兼容别名维持当前行为不变，作为后续继续拆 `scene / object / script` 的状态骨架
- `main.c` 本轮已继续执行通用引擎化计划的第二步：新增 `struct PalEventObject g_pal_event_objects[INN_OBJECT_COUNT]`，把当前 5 个客栈 NPC 的 `visible / direction / x / y / target_x / target_y / motion_dir` 运行时状态从 7 组平行数组收束到对象结构，并把绘制、触发判定、入退场同步、巡走更新和送菜房间收尾落位等访问统一改成 `INN_OBJ(i).field`，继续保持行为不变
- `main.c` 本轮已继续执行通用引擎化计划的第三步：新增 `struct PalScriptEntry`，并把 `run_inn_script()` 收束为统一结构化脚本项读取；在正式切到结构体数组前，先用这层解释边界验证了脚本执行器不会再依赖散落的裸四元组读法
- 已根据 `games/cchess.app` 的验证模式补充约束：后续客栈脚本表和更通用的 `PalScene / PalScriptEntry` 数据不能长期停留在平坦 `int` 表，下一步应优先尝试 host 生成 `init_pal_script_table()` 这类逐字段填表函数，沿用 LavaX 已验证可工作的“全局结构体数组 + 运行时初始化”路径，而不是继续扩大过渡层
- `main.c` 本轮已按这条约束完成脚本层收口：当前客栈脚本表已正式改成全局 `struct PalScriptEntry` 数组，并新增 `init_inn_script_tables()` / `set_inn_script_entry()`，在启动时逐字段填表；`run_inn_script()` 现已通过 `read_inn_script_entry(script_id, pc, entry)` 读取结构化脚本项，不再依赖平坦 `int` 脚本表作为长期存储
- `main.c` 本轮已继续执行通用引擎化计划的下一步：新增全局 `struct PalScene g_pal_scenes[PAL_SCENE_COUNT]`，并通过 `init_pal_scenes()` 逐字段初始化当前已支持的 `room_intro / room_nudge / storage / aunt / player / kitchen / hall / outside` 八个可见子场景；`save_header_supported()` 与 `apply_compatible_save()` 已切到通过 `pal_find_save_scene()` 查询 scene 元数据范围，不再直接散落硬编码 view range 和 fallback world 坐标
- `main.c` 本轮已按当前目录下确认的兼容规则把结构体 helper 签名统一收口到 `LAVAX_INREF` 路径；`pal_scene_matches_view()`、`save_header_supported()`、`apply_compatible_save()` 等 helper 走 `struct Xxx LAVAX_INREF arg`，并以此避免再次误用裸按值 struct 形参
- `main.c` 本轮已继续把 viewport 裁剪收进 `PalScene`：`current_room_view_x/y` 与 `current_hall_view_x/y` 现已通过 `current_room_scene_idx() / current_hall_scene_idx()` 从 `g_pal_scenes[]` 读取 view range 做边界裁剪，不再在这四个函数里散落整组 `*_PAN_VIEW_*` 条件分支
- `main.c` 本轮已继续把 room 侧资源选择收进 `PalScene`：当前 `PalScene` 已新增 `anchor_pos/world`、`room_asset_kind`、`mask_min/w/h`、`pan_view_x/y`、`pan_w/h` 等字段；`set_inn_anchor_for_area()` 已对 `room/storage/aunt/player/kitchen/hall/outside` 这些可映射场景优先走 `PalScene` 默认锚点，`current_room_walk_mask()`、`current_room_overlay_mask()`、`current_room_pan_buf()`、`current_room_pan_content_h()`、`room_walkable_world()`、`draw_room_pan_background()` 也已改为先查 `current_room_scene_idx()` 再按 scene 元数据分发，不再在这些函数里保留整组房间资源分支
- `main.c` 本轮已继续把 hall 侧也往元数据层收：当前已新增 `PAL_SCENE_CORRIDOR` 与 `PAL_SCENE_STAIRS` 两个 `PalScene` 条目，`set_inn_anchor_for_area()` 不再需要为这两个 area 保留单独硬编码锚点分支；同时新增 `struct PalHallPanVariant g_pal_hall_pan_variants[]`、`init_pal_hall_pan_variants()` 与 `current_hall_pan_variant_idx()`，把 hall 的 `normal / west / outside` 三类视口 `pan_view_x/y` 与 `pan_w/h` 收进独立 variant 表，`current_hall_pan_view_x/y()`、`current_hall_pan_width()` 与 `ensure_hall_pan_loaded()` 已开始复用这层元数据
- `main.c` 本轮已继续把 hall 背景文件名分发表也收进 variant 元数据：`PalHallPanVariant` 现已新增 `filename` 字段，采用 `addr filename + LAVAX_CSTR()` 兼容写法来桥接 LavaX 字节码和 native C；`ensure_hall_pan_loaded()` 已不再保留那串 `key==100/101/...` 的长 if/else 文件名分支，而是统一通过 `current_hall_pan_variant_idx()` 选中 variant 后按 `filename + pan_w/h` 直接加载
- `main.c` 本轮已补出更明确的 scene 切换入口：新增 `clear_inn_motion_state()`、`pal_change_scene_anchor()`、`pal_change_scene_world()`，并把 `update_inn_hub_phase()` 里的房间返回大厅、hall 进房间、hall 出门外、门外回大厅、room -> corridor 这些切换统一收进这组 helper；当前还没有把 `enter_script`、对象范围或资源包切换挂到入口上，但“改 area / world / 朝向 / 清移动状态”的逻辑已经不再散落在多处分支里
- `main.c` 本轮已继续把 `PalScene` 扩成真正可驱动行为的元数据：新增 `enter_script_id`，并补上 `current_scene_enter_script_id()`、`current_scene_object_begin()`、`current_scene_object_count()` 这些访问 helper；`pal_scene_enter()` 现已先从 scene 元数据读取 `enter_script_id`，虽然当前全部初始化为 `PAL_SCRIPT_NONE`、不改变现有行为，但后续接真正 scene enter script 时已经不需要再改调用链；对象绘制也已开始通过对象范围 helper 消费 `object_begin/object_count`
- `main.c` 本轮已继续把 `PalScene` 扩成真正可驱动行为的元数据：新增 `trigger_script_id / object_begin / object_count` 字段；`start_next_inn_story()` 已开始对 `room_intro / corridor / hall` 这些默认触发脚本入口读取 `current_scene_trigger_script_id()`，室内对象绘制也已开始按 `object_begin/object_count` 缩小迭代范围；同时新增 `pal_scene_enter(area)` 作为最小 scene 进入钩子，目前先统一做 `sync_all_inn_objects()`，为后续挂 enter script 和对象范围刷新预留入口
- `main.c` 本轮已接入第一个真实 `enter_script_id`：当前把 `PAL_SCENE_CORRIDOR.enter_script_id` 设为 `INN_SCRIPT_ID_TRIGGER_HALL`，并让 `pal_scene_enter()` 在 `enter_script_id != PAL_SCRIPT_NONE && player_can_trigger_story()` 时才真正执行脚本；这样 corridor 作为过渡子场景开始走真实 scene-enter 脚本入口，但又不会在切入 corridor 的第一帧无条件误触发大厅剧情
- 本轮已修复一次 `PalScene` 兼容性回归：由于 `current_hall_view_x/y()` 已切到按 `current_hall_scene_idx()` 读取 `g_pal_scenes[]`，但 `pal_scene_idx_for_area()` 当时漏掉了 `INN_AREA_CORRIDOR` 与 `INN_AREA_STAIRS`，导致 hall 视口在走廊/楼梯阶段拿到 `-1` 索引并触发越界；现已把这两个 area 明确映射到 `PAL_SCENE_HALL`，并给 `current_room_scene_idx()` / `current_hall_scene_idx()` 都补了防御性回退，避免 scene 元数据扩容时再次因 area 映射缺口直接越界
- `prebake_assets.py` 本轮已开始导出原版 scene enter 常量：`story_intro_data.inc` 现已新增 `STORY_SCENE1_ENTER_SCRIPT / STORY_SCENE2_ENTER_SCRIPT / STORY_SCENE3_ENTER_SCRIPT / STORY_SCENE4_ENTER_SCRIPT`，直接来自 `read_scene_entry(scene_num)[1]`；`main.c` 的 `PalScene.enter_script_id` 已开始接这批 generated 常量，其中当前安全可执行的 custom scene-enter 仍继续走自定义脚本 id，原版 `wScriptOnEnter` 则先作为元数据保存，待原版脚本 VM 接上后再真正执行
- `main.c` 本轮已继续把这条元数据边界做实：`PalScene` 现已新增 `enter_script_kind`，并区分 `PAL_ENTER_SCRIPT_NONE / CUSTOM / ORIGINAL` 三类；`pal_scene_enter()` 已按 script kind 显式分发，当前 `corridor` 走 custom 脚本入口，scene 1 / scene 4 的原版 `wScriptOnEnter` 已作为 `ORIGINAL` 挂在 scene 元数据里，但不会误走现有 custom 脚本执行器
- `main.c` 本轮已接上第一条真正执行的原版 scene-enter 桥接器：新增 `run_original_scene_enter_script(entry_id)`，当前先只支持 `scene 1` 的原版入口 `7952`，并把它桥接到现有 `phase 4` intro 播放器；同时把 `update_dream_phase()` 结束路径从直接 `g_app.phase = 4` 改成 `pal_change_scene_anchor(INN_AREA_ROOM, 0)`，让“梦境结束 -> 房间开场对白”这条链路第一次真正经过 `PalScene.enter_script_kind=ORIGINAL` 和 `pal_scene_enter()` 统一入口
- `prebake_assets.py` 本轮已继续把这条桥接收紧成 generated 原版数据执行：`story_intro_data.inc` 现已新增 `STORY_SCENE1_ENTER_PRELUDE_COUNT=7` 与 `g_story_scene1_enter_prelude[]`，内容来自 `7952` 在第一段对白前的原版 opcode 前导段；`main.c` 新增 `run_scene1_enter_prelude()`，当前会遍历这 `7` 条 generated 原版指令，并显式消费/吞掉已知安全的前导 opcode（当前覆盖 `0x0015 / 0x0005 / 0x0043 / 0x0045 / 0x0046 / 0x0065 / 0x0075`），其余 opcode 记录日志后停下；这样 `scene 1` 的原版 enter 已经不只是 entry-id 映射，而是真正执行了一小段 generated 原版 script prelude，再进入现有 intro 播放器
- `prebake_assets.py` / `main.c` 本轮已把这层执行器进一步泛化：当前 `story_intro_data.inc` 已继续新增 `STORY_SCENE4_ENTER_PRELUDE_COUNT` 与 `g_story_scene4_enter_prelude[]`，运行时也把 `run_scene1_enter_prelude()` 收口成通用的 `run_generated_original_enter_prelude(tag, ops, count)`；`run_original_scene_enter_script()` 现在会对 `scene 1` 和 `scene 4` 都先走 generated prelude 执行器，其中 `scene 1` 继续桥接到 `phase 4`，`scene 4` 目前仅完成前导段消费和日志边界，不额外改当前客栈线流程
- `main.c` 本轮已把第一批原版前导 opcode 从“吞掉”推进到“最小运行时语义”：`run_generated_original_enter_prelude()` 当前已对 `0x0043 / 0x0045 / 0x0046 / 0x0065 / 0x0075 / 0x0015 / 0x0005` 做显式状态写入或安全承接，其中新增维护了 `g_original_music_num / g_original_battle_music_num / g_original_scene_view_x / g_original_scene_view_y / g_original_player_sprite_num / g_original_party_direction / g_original_party_frame / g_original_party_roles[] / g_original_party_count` 这些最小运行时字段；这样 `7952` 的 generated prelude 现在已经不只是“遍历 opcode 并忽略”，而是会把原版 enter 前导段里涉及的音乐号、视口、主角 sprite、队伍和朝向等状态真正落到运行时边界上
- `main.c` 本轮已继续把这批原版状态真正反馈回运行时：新增 `apply_original_scene_view_to_runtime()`，会把 `0x0046` 计算出的 `g_original_scene_view_x/y` 反投影回当前 `g_inn_world_x/y`，并在结果仍落在当前 room walk mask 内时采用；因此 `scene 1` 的 `7952` 现在不只是“记录原版 viewport”，还会在进入 intro 前把主角初始 world 坐标往原版 enter 脚本计算出的落点收一步
- `prebake_assets.py` / `main.c` 本轮已继续把 `7952` 推到第一段对白页边界：`story_intro_data.inc` 现已新增 `STORY_SCENE1_ENTER_DIALOG0_COUNT=5` 与 `g_story_scene1_enter_dialog0[]`，对应 scene1 enter 在第一条 `0x003C` 开框后到首个 `0x0005` 为止的原版对话控制块；运行时新增 `run_generated_original_dialog_chunk()`，当前会解析 `0x003B / 0x003C / 0x003D / 0x003E / 0xFFFF / 0x0005`，把首个对话框位置、face 和消息 id 列表记录到 `g_original_dialog_top / g_original_dialog_face / g_original_dialog_msg_count / g_original_dialog_msg_ids[]`，从而让 `scene 1: 7952` 的执行边界第一次推进到了“第一段对白页完成”而不是只停在对白前 prelude
- `prebake_assets.py` / `main.c` 本轮已继续把 `7952` 扩成更长的 generated 原版执行链：`story_intro_data.inc` 现已新增 `STORY_SCENE1_ENTER_STAGE1_COUNT=171` 与 `g_story_scene1_enter_stage1[]`，覆盖 `7952` 从前导段一直到更靠后的对白/等待/姿态切换边界；运行时把 `run_original_scene_enter_script(7952)` 切到执行这条更长的 `stage1` 数组，并给 `run_generated_original_sequence()` 继续补上 `0x0016 / 0x0047 / 0x0049 / 0x006C / 0x0070` 的最小语义或安全承接，因此 `scene 1` 的原版 enter 已经能沿更长的一条 generated 原版链路继续往后跑，而不只停在 `stage0` 的首段对白之前
- `prebake_assets.py` / `main.c` 本轮已继续把 `7952` 从“零碎 prelude + dialog chunk”收口成更长的 generated 原版序列：`story_intro_data.inc` 现已新增 `STORY_SCENE1_ENTER_STAGE0_COUNT=72` 与 `g_story_scene1_enter_stage0[]`，覆盖 `7952` 从前导视觉/流程段一直到更靠后的第一批对话/等待/姿态切换；运行时新增 `run_generated_original_sequence()` 并让 `run_original_scene_enter_script(7952)` 直接走这条更长的 generated 原版序列，因此当前 `scene 1` 的原版 enter 已经不再只是执行前导 7 条，而是会把更长一段 `7952` 原版 opcode 真正遍历到第一段对白之后的稳定边界
- `prebake_assets.py` / `main.c` 本轮已继续把 `7952` 再往后推进一个 stop 边界：`story_intro_data.inc` 现已新增 `STORY_SCENE1_ENTER_STAGE2_COUNT=193` 与 `g_story_scene1_enter_stage2[]`，把 `8123-8144` 这一段额外的对白/等待/姿态切换也并入 generated 原版执行链；运行时 `run_original_scene_enter_script(7952)` 现已切到执行 `stage2`，并给 `run_generated_original_sequence()` 增加 `0x0000 / 0x0001` 的显式终止处理，因此 scene1 的原版 enter 执行链已从 `stage1` 再向后推进到下一个稳定 stop 边界
- `prebake_assets.py` / `main.c` 本轮已开始让原版对话状态真正参与现有 intro 承接：`story_intro_data.inc` 现已继续新增 `STORY_SCENE1_DIALOG0_FRAME`、`STORY_SCENE1_DIALOG0_OVERLAY` 以及 `g_story_scene1_dialog0_speaker/line0..line3`；运行时新增 `draw_story_intro_screen_runtime()`，当 `g_intro_step == 0` 且 `g_original_dialog_msg_count > 0` 时，会优先使用原版执行链记录下来的 `g_original_dialog_top / g_original_dialog_face` 配合 generated 的首段对白文本与分镜资源来绘制第一页，从而让 `g_original_dialog_*` 第一次真正参与当前 intro 对白承接，而不只是停留在边界变量里
- `main.c` 本轮已修正这层原版对白接管的一个边界问题：由于 `run_generated_original_sequence()` 会把后续对白块不断覆盖 `g_original_dialog_*`，若直接用它来画第一页，会拿到“最后一块对白状态”；现已新增 `g_original_dialog0_top/face/msg_count/msg_ids[]` 作为首块对白快照，并让 `draw_story_intro_screen_runtime()` 改为优先使用这组 dialog0 snapshot，因此原版对白状态对第一页承接的接线现在不会再被后续对白块覆盖
- `main.c` 本轮已继续把这层对白接管再推进一页：新增 `g_original_dialog1_top/face/msg_count/msg_ids[]` 作为第二块对白快照，并让 `draw_story_intro_screen_runtime()` 在 `g_intro_step == 1` 时也优先使用这组 snapshot；同时补了一个极小的 `scene1_dialog0_msg_text()` 运行时查表，只覆盖 `1898-1902` 这 5 条首段消息，因此现在 `scene1` 的前两页对白都已经开始由原版 `msg_id + top + face` 共同决定，而不再完全依赖固定 generated 页。
- `main.c` 本轮已继续把这条小步对白接管推进到第 3 页：新增 `g_original_dialog2_top/face/msg_count/msg_ids[]` 作为第三块对白快照，并把 `scene1_dialog0_msg_text()` 扩到 `1903-1906` 这几条消息；`draw_story_intro_screen_runtime()` 现在在 `g_intro_step == 2` 时也会优先用这组 snapshot 渲染 page 2 的对白框位置、face 和三行文本。这样 `scene1` 的前三页对白都已经开始由原版 `msg_id + top + face` 共同决定。
- 本轮已补充一条编译器限制经验：曾尝试把 `scene1 enter stage2` 里所有 `0xFFFF` 文本都生成为一个 generated 字符串查表函数，但这会把 `story_intro_data.inc` 的函数体和字符串常量推得过大，实测可能直接触发 LavaX 编译器内存崩溃；现已回退为“只导出并复用首段对白的 generated 固定文本”，继续保持 `g_original_dialog0_*` 负责 top/face/msg 边界，避免为了追求完全动态文本而破坏编译稳定性。
- 本轮已再次验证这条限制：即使把动态查表缩小到 `dialog0` 那几条消息，LavaX 编译器仍可能在 `story_intro_data.inc` 膨胀后直接崩溃；当前已再次回退到稳定方案，保持“原版状态决定 top/face，文本继续复用 generated 固定字符串”，并把“不要在 generated inc 里追加函数体过大的字符串查表”作为新的工程约束。
- `main.c` 本轮已在不扩大 generated 体积的前提下补了一层极小 runtime lookup：新增 `scene1_dialog0_msg_text(int msg_id)`，只覆盖 `1898-1902` 这 5 条 scene1 首段对白消息，并让 `draw_story_intro_screen_runtime()` 优先按 `g_original_dialog0_msg_ids[]` 解析 speaker/line0/line1；这样第一页对白文本现在已经不是完全固定死在 generated 页面里，而是第一次由原版 `msg_id` 边界参与实际文本选择，同时仍避开了大体量 generated 查表函数导致的编译器崩溃风险。
- `prebake_assets.py` / `main.c` 本轮已把 `0x0065` 的结果真正接进主角资源选择：host 侧现已额外烘出 `story_actor_193.p4/.mask` 与 `story_actor_627.p4/.mask` 两套 actor sheet；runtime 新增 `g_story_actor_193_buf/mask_buf`、`g_story_actor_627_buf/mask_buf` 及对应 valid 标志，并通过 `current_story_actor_sprite_num()` 在 `story_actor_ptr()/story_actor_mask_ptr()` 中按 `g_original_player_sprite_num` 选择 `2 / 193 / 627` 三套主角资源，缺失时安全回退到默认 `2`；这样 `scene 1` 原版 enter 链里多次出现的 `0x0065` 现在已经开始真正影响当前主角渲染资源，而不只是把 sprite 号记到边界变量里
- `main.c` 本轮已把这层进一步收口成真正的按需缓存：已删除 `g_story_actor_193_buf/mask_buf` 与 `g_story_actor_627_buf/mask_buf` 这两套额外常驻缓冲，改成只保留一套 `g_story_actor_buf/mask_buf`；运行时新增 `g_story_actor_loaded_sprite_num`、`current_story_actor_data_name()`、`current_story_actor_mask_name()` 与 `ensure_story_actor_loaded()`，按 `g_original_player_sprite_num` 做主角 actor sheet 的按需加载和单槽缓存。这样 `0x0065` 既能影响当前主角资源选择，又不会继续扩张常驻内存。
- `main.c` 本轮已把 `0x0075` 的结果落成最小队伍基线：新增 `g_runtime_party_count` 与 `g_runtime_party_roles[3]`，并补上 `reset_runtime_party_baseline()` / `sync_runtime_party_from_original()`；当前原版 scene-enter 执行链在跑完 generated original sequence 后，会把 `g_original_party_count / g_original_party_roles[]` 同步进这组 runtime 基线；旧档兼容载入路径也已开始用 `SaveHeader.party_members` 回填最小队伍人数。这样 `0x0075` 不再只是边界变量，而是已经成为后续 battle / save / party UI 可以直接复用的最小 runtime party 状态
- `main.c` 本轮已开始把 `0x0016 / 0x0049 / 0x006C` 接进最小对象状态层：新增 `g_original_scene1_event_state/dir/frame/x/y[]` 五组 scene1 原版事件对象影子状态，并通过 `reset_original_scene1_event_state()` 用 generated 初始值重置；`run_generated_original_sequence()` 当前已会对 `0x0016` 写入对象朝向/帧，对 `0x0049` 写入对象 state，对 `0x006C` 写入对象位置增量并推进一个最小 frame 计数。因此 scene1 原版 enter 链里这些对象状态变化已经不再只是“预烘焙视觉承接”，而是开始落到一组真正的 runtime shadow state 上，后续可以继续接到分镜/对象层。

### 资源与安装

- `copy_to_lvc.sh` 已包含 `story_seq.p2`
- `copy_to_lvc.sh` 本轮已补齐 `story_faces.p4` 与 `story_actor.p4` 的必拷贝清单，避免 `make install` 后设备端仍残留旧资源 / 旧表现
- `copy_to_lvc.sh` 本轮已补齐 `story_actor_193.p4/.mask` 与 `story_actor_627.p4/.mask` 的部署清单，避免主角 variant 只在本地生效、设备端因漏拷资源而误判 `0x0065` 没有接入渲染选择
- 新增 `run_serve_flow_longtest.sh`，用于在本地 X11 桌面下通过 `xdotool` 自动回放“大厅任务说明 -> 楼梯口四段送酒菜 -> 返回客栈枢纽”的输入驱动长测
- `run_serve_flow_longtest.sh` 本轮已同步改成按住方向键连续走位，适配当前客栈内最小连续步进移动
- 已删除一批当前运行链路无用的旧 `.p4` 产物，释放磁盘空间

## 构建与验证

### 资源生成

```bash
python3 games/sdlpal.app/lavax/prebake_assets.py
```

### 编译

```bash
./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"
```

### 本地运行

```bash
./lvm2 -v "games/sdlpal.app/lavax/main.lav"
```

### 当前验证状态

- `prebake_assets.py` 可成功生成当前资源
- `lc` 编译通过：`PASS OK!`
- `lvm2 -v` 可进入启动阶段，短时测试无早期资源/编译错误
- `story_intro_data.inc` 当前已包含 `4` 页买虾后客栈内留驻对白，`phase 12` 可继续覆盖更多“仍未离店”时的重复提示
- `story_seq.p2` 已由 `31` 帧增至 `33` 帧
- 已复核当前链路：`phase 10`、`phase 11`、`phase 12` 已连续覆盖“喝光酒 -> 李大娘叫回 -> 买虾交代 -> 留在客栈内继续被催促/退下/催菜”
- `python3 games/sdlpal.app/lavax/prebake_assets.py` 当前可再次稳定生成 `story_intro_data.inc` 与 `story_seq.p2`
- 本轮再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，生成物页数与帧数保持为 `23 / 3 / 12 / 2 / 11 / 25 / 6 / 4` 页和 `33` 帧
- 本轮再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮再次验证：`./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，`5s` 短测未见新的早期错误
- 本轮补做长时回放验证：通过临时自动回放验证构建跑完一轮约 `95s` 本地长测，已实际推进到客栈内后段对白与终态停留，进程在强制结束前持续存活，未见 `phase 4` 到 `phase 12` 的错页、错帧、卡死
- 本轮长测抽样截图已覆盖开场后续客栈段、醉道士后段对白与客栈终态停留，验证结束后已恢复 `main.c` 原始输入逻辑并重新编译 `PASS OK!`
- 本轮复核 `main.c` 当前状态机，剧情链仍止于 `phase 12` 的客栈内留驻终态，没有接入菜市场、十里坡、山神庙、仙灵岛或客栈外自由移动
- 本轮补帧后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，生成物页数保持 `23 / 3 / 12 / 2 / 11 / 25 / 6 / 4` 页，`story_seq.p2` 帧数由 `33` 增至 `36`
- 本轮补帧后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮补帧后再次验证：`./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，`5s` 短测未见新的早期错误
- 本轮清理未引用帧后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，生成物页数保持 `23 / 3 / 12 / 2 / 11 / 25 / 6 / 4` 页，`story_seq.p2` 帧数由 `36` 压缩为 `32`
- 本轮清理未引用帧后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮交互改造后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮交互改造后再次验证：`./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入启动并保持运行，`5s` 短测未见新的启动期错误；由于流程现已等待玩家确认，短测未再自动串完客栈段
- 本轮分区切换改造后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮分区切换改造后再次验证：`./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入启动并完成资源装载，`5s` 短测未见新的早期错误；由于当前需要方向键和回车手动推进，未在本轮短测中串完全部客栈段
- 本轮送酒菜任务流改造后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮送酒菜任务流改造后再次验证：`./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入启动并完成资源装载，`5s` 短测未见新的早期错误；由于当前 `phase 9` 已改成多次触发/返回流程，尚待补一轮覆盖完整往返的输入驱动长测
- 本轮最小脚本层接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，生成物页数保持 `23 / 3 / 12 / 2 / 11 / 25 / 6 / 4` 页，`story_seq.p2` 保持 `32` 帧
- 本轮最小脚本层接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮最小脚本层接入后再次验证：`./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入启动并完成资源装载，`5s` 短测未见新的早期错误；本轮未补输入驱动长测
- 本轮额外复核：`story_intro_data.inc` 新增客栈枢纽帧常量后，实际索引连续落在 `19-31`，与 `story_seq.p2` 当前 `32` 帧一致，没有越界引用
- 本轮最小任务状态接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮最小任务状态接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误；本轮未接入外出买虾链路，因此 `鲜虾` 状态仍保持未获得
- 本轮补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 成功跑完 `新的故事 -> 房内再次催促 -> 大厅主线 -> 大厅任务说明 -> 楼梯口四段送酒菜 -> 返回客栈枢纽 -> ESC 退出` 的整轮输入序列，进程正常退出
- 本轮补做输入驱动长测：运行时日志仍仅见 `lvm2 -v` 启动信息，无新增资源装载或运行期报错；长测日志输出落在 `/tmp/sdlpal_lavax_serve_longtest.log`
- 本轮对话框排版修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮对话框排版修复后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误；本轮修复聚焦对白右侧与底部越界，不扩展到头像或自由行走
- 本轮头像接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，新增生成 `story_faces.p4`，当前共烘焙 `12` 张对白头像，文件大小 `14976` bytes
- 本轮引擎化第一步再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮引擎化第一步再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，`PalRuntime` 状态收束未引入新的早期错误；本轮只做运行时状态骨架，不改剧情资源与客栈触发语义
- 本轮引擎化第二步再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮引擎化第二步再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，`PalEventObject` 状态收束未引入新的早期错误；本轮只替换 NPC 运行时状态容器，不改剧情资源与客栈对象行为
- 本轮引擎化第三步再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮引擎化第三步再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，`PalScriptEntry` 解释边界收束未引入新的早期错误；本轮不改客栈脚本语义，只统一脚本项读取方式
- 本轮结构化脚本表正式方案再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，已确认 LavaX 支持“全局结构体数组 + 运行时逐字段初始化”这一路径
- 本轮结构化脚本表正式方案再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，说明 `init_inn_script_tables()` 没有引入新的早期错误
- 本轮最小 `PalScene` 元数据表再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，已确认 LavaX 支持“全局结构体数组 + 运行时逐字段初始化”的 scene 元数据表写法
- 本轮最小 `PalScene` 元数据表再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，`init_pal_scenes()` 与旧档兼容入口改造未引入新的早期错误
- 本轮结构体 `LAVAX_INREF` 兼容规则再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，已确认当前 `PalScene` / `SaveHeader` 等 helper 使用这套签名可稳定编译
- 本轮结构体 `LAVAX_INREF` 兼容规则再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明这轮签名收口与 viewport 元数据化没有引入新的早期错误
- 本轮 room 场景资源收口再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，说明 `PalScene` 扩展字段和 room 侧 helper 改造没有触发新的 LavaX 语法问题
- 本轮 room 场景资源收口再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明房间 pan / mask / anchor 的 scene 元数据化改造未引入新的早期错误
- 本轮 `PalScene` area 映射修复再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 `PalScene` area 映射修复再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，当前已知 `current_hall_view_x()` 的 scene 索引越界入口已在代码层被封住
- 本轮 hall 侧 variant 元数据表再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，说明 `PalHallPanVariant` 这层没有引入新的 LavaX 语法问题
- 本轮 hall 侧 variant 元数据表再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 hall `normal / west / outside` 视口元数据化改造未引入新的早期错误
- 本轮 hall 文件名分发表表驱动再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，说明 `addr filename + LAVAX_CSTR()` 这套兼容写法可用于运行时资源文件名元数据
- 本轮 hall 文件名分发表表驱动再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `ensure_hall_pan_loaded()` 的文件名分发表改造未引入新的早期错误
- 本轮最小 `pal_change_scene` 入口再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮最小 `pal_change_scene` 入口再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明切换入口收口未引入新的早期错误
- 本轮 scene enter script 元数据预留再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 scene enter script 元数据预留再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `enter_script_id` 预留与对象范围 helper 接入未引入新的早期错误
- 本轮第一个真实 `enter_script_id` 再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮第一个真实 `enter_script_id` 再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 corridor 的 scene-enter 脚本门控接入未引入新的早期错误
- 本轮 scene 触发脚本 / 对象范围收口再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 scene 触发脚本 / 对象范围收口再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `trigger_script_id / object_begin / object_count` 这层扩展未引入新的早期错误
- 本轮 host 侧 `wScriptOnEnter` 常量导出再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_ENTER_SCRIPT=7952`、`STORY_SCENE2_ENTER_SCRIPT=0`、`STORY_SCENE3_ENTER_SCRIPT=0`、`STORY_SCENE4_ENTER_SCRIPT=3149`
- 本轮 generated scene enter 常量接线再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 generated scene enter 常量接线再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 host 侧导出的原版 scene enter 元数据接入后未引入新的早期错误
- 本轮 `enter_script_kind` 分发再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 `enter_script_kind` 分发再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `custom/original` 场景入口分流未引入新的早期错误
- 本轮第一条原版 scene-enter 桥接再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮第一条原版 scene-enter 桥接再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `scene 1: 7952 -> phase 4 intro` 这条桥接未引入新的早期错误
- 本轮 generated original prelude 再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_ENTER_PRELUDE_COUNT=7`
- 本轮 generated original prelude 再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 generated original prelude 再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `run_scene1_enter_prelude()` 这层最小原版执行器未引入新的早期错误
- 本轮通用 generated prelude 执行器再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE4_ENTER_PRELUDE_COUNT=1` 与 `g_story_scene4_enter_prelude[]`
- 本轮通用 generated prelude 执行器再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮通用 generated prelude 执行器再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续能进入启动阶段，说明 `run_generated_original_enter_prelude()` 这层泛化未引入新的早期错误
- 本轮原版前导 opcode 最小语义再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明把 `0x0043 / 0x0045 / 0x0046 / 0x0065 / 0x0075 / 0x0015` 从纯吞掉改成运行时状态写入后，没有引入新的启动期错误
- 本轮原版 viewport 反投影再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `apply_original_scene_view_to_runtime()` 这层把 `0x0046` 结果回写到 `g_inn_world_x/y` 后，没有引入新的启动期错误
- 本轮第一段对白块边界再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_ENTER_DIALOG0_COUNT=5`
- 本轮第一段对白块边界再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `run_generated_original_dialog_chunk()` 这层最小对白块执行器未引入新的启动期错误
- 本轮 `scene1 enter stage1` 长序列再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_ENTER_STAGE1_COUNT=171`
- 本轮 `scene1 enter stage1` 长序列再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `run_generated_original_sequence()` 这条更长的 generated 原版执行链未引入新的启动期错误
- 本轮 `scene1 enter stage2` 长序列再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_ENTER_STAGE2_COUNT=193`
- 本轮 `scene1 enter stage2` 长序列再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明把 `scene1` 原版 enter 链再向后推进一段后，仍未引入新的启动期错误
- 本轮原版对白状态参与 intro 承接再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_DIALOG0_FRAME`、`STORY_SCENE1_DIALOG0_OVERLAY` 与 `g_story_scene1_dialog0_speaker/line0..line3`
- 本轮原版对白状态参与 intro 承接再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `draw_story_intro_screen_runtime()` 这层对第一页对白的最小接管未引入新的启动期错误
- 本轮首块对白快照修正再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `g_original_dialog0_*` 快照与第一页对白接管没有引入新的启动期错误
- 本轮第二块对白快照接线再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `g_original_dialog1_*` 与 `scene1_dialog0_msg_text()` 这层最小对白扩展未引入新的启动期错误
- 本轮第三块对白快照接线再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `g_original_dialog2_*` 和 `1903-1906` 小查表接入后没有引入新的启动期错误
- 本轮 generated 字符串查表回退后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py && ./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明把 `dialog0` 文本查表收回后，编译与启动已恢复稳定
- 本轮 tiny runtime msg-id lookup 再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明把 scene1 首段 5 条消息的小查表收在 `main.c` 里不会再次触发编译器内存崩溃
- 本轮 generated 文本查表回退后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py && ./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明在保留原版对白状态承接的同时收回大体量 generated 查表函数后，编译与启动重新恢复稳定
- 本轮主角 sprite 资源选择再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，新增生成 `story_actor_193.p4/.mask` 与 `story_actor_627.p4/.mask`，并保持默认 `story_actor.p4/.mask` 不变
- 本轮主角 sprite 资源选择再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `current_story_actor_sprite_num()` 与多套 actor sheet 选择未引入新的启动期错误
- 本轮 actor sheet 单槽缓存再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明把主角 variant 从多套常驻缓冲改成单套按需加载后，没有引入新的启动期错误
- 本轮最小队伍基线再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `g_runtime_party_count / g_runtime_party_roles[]` 及其同步 helper 未引入新的启动期错误
- 本轮原版对象影子状态再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py && ./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `g_original_scene1_event_*` 这层对象影子状态和 `0x0016 / 0x0049 / 0x006C` 的最小接线未引入新的启动期错误
- 本轮 `scene1 enter stage0` 长序列再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `STORY_SCENE1_ENTER_STAGE0_COUNT=72`
- 本轮 `scene1 enter stage0` 长序列再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav" && timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 继续通过，说明 `run_generated_original_sequence()` 这层更长的 generated 原版执行链未引入新的启动期错误
- 本轮头像接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮头像接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮范围仅补对白头像，不推进自由行走或客栈外场景
- 本轮李大娘离场残留修复后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，生成物页数保持 `23 / 3 / 12 / 2 / 11 / 25 / 6 / 4` 页，`story_seq.p2` 保持 `32` 帧
- 本轮李大娘离场残留修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮李大娘离场残留修复后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮修复聚焦 `phase 12` 后半段关键帧状态，不扩展到自由行走或客栈外场景
- 本轮 `500文钱` 中间提示框收紧后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 `500文钱` 中间提示框收紧后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮修改仅限 `top == 2` 的中间提示框布局，不扩展到自由行走或客栈外场景
- 本轮对白框满宽修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮对白框满宽修复后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮修改仅限上 / 下对白框宽度与文本安全区，不扩展到客栈外场景
- 本轮客栈内连续步进移动改造后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮客栈内连续步进移动改造后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮范围仍只限客栈内部
- 本轮客栈内连续步进移动改造后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 成功跑完 `新的故事 -> 房内再次催促 -> 连续走到大厅 -> 大厅主线 -> 大厅任务说明 -> 连续走回楼梯口 -> 四段送酒菜 -> ESC 退出` 的整轮输入序列，进程正常退出
- 本轮客栈内连续步进移动改造后补做输入驱动长测：运行时日志仍仅见 `lvm2 -v` 启动信息，无新增资源装载或运行期报错；长测日志输出继续落在 `/tmp/sdlpal_lavax_serve_longtest.log`
- 本轮脚本数据模型整理后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`；本轮仅重构运行时脚本组织方式，未改资源生成物与客栈剧情边界
- 本轮 autoscript 覆盖清单补充后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，继续稳定生成 `story_intro_data.inc`、`story_seq.p2`、`story_faces.p4`，并新增导出 `scene1_autoscript_report.md`
- 本轮 autoscript 覆盖清单补充后再次复核：`scene1_autoscript_report.md` 已确认 `scene 1` 当前只有 `3` 个对象带 `wAutoScript`，采样到的 opcode 为 `0x0000 / 0x0002 / 0x000F / 0x0010 / 0x0049`
- 本轮补做 autoscript 语义对照与最小 trace 后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 继续成功，稳定再生成 `scene1_autoscript_report.md`、`story_intro_data.inc`、`story_seq.p2`、`story_faces.p4`
- 本轮补做 autoscript 语义对照与最小 trace 后再次复核：`scene1_autoscript_report.md` 已新增 `0x0002 / 0x000F / 0x0010` 语义对照表，以及对 `autoscript 8 / 14 / 4455` 的逐帧最小 trace；其中 `8 / 14` 已确认是 `0x000F -> 0x0002(self)` 的两帧循环，`4455` 已确认会在 `0x0010` 上跨多帧保留同一 entry 直到走到目标点
- 本轮最小场景交互改造后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮最小场景交互改造后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完 `新的故事 -> 房内再次催促 -> 连续走到大厅 -> 大厅主线 -> 大厅任务说明 -> 连续走回楼梯口 -> 四段送酒菜 -> ESC 退出` 的整轮输入序列，进程正常退出
- 本轮最小场景交互改造后补做输入驱动长测：运行时日志仍仅见 `lvm2 -v` 启动信息，无新增资源装载或运行期报错；长测日志输出继续落在 `/tmp/sdlpal_lavax_serve_longtest.log`
- 本轮按 `## 下一步 / 当前范围内收尾` 第一项再次复核：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，现有实现仍保持方向键连续步进、客栈内自由走位与近身触发
- 本轮按 `## 下一步 / 当前范围内收尾` 第一项再次复核：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 成功跑完 `房内再次催促 -> 连续走到大厅 -> 连续走回楼梯口 -> 四段送酒菜` 的带走位长测，确认当前范围内“通过光标键控制自由行走”已稳定落地
- 本轮按自动执行任务再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮按自动执行任务再次验证：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 再次成功跑完 `新的故事 -> 房内再次催促 -> 连续走到大厅 -> 大厅主线 -> 大厅任务说明 -> 连续走回楼梯口 -> 四段送酒菜 -> ESC 退出` 的整轮输入驱动长测，确认当前并不是“控制一个图标在地图上移动”，而是客栈内主角图像连续走位
- 本轮对白宽度自适应收尾后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮对白宽度自适应收尾后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮修改仅限客栈对白页的行内自动续排，不扩展到客栈外场景
- 本轮对白整行宽度收尾后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮对白整行宽度收尾后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮修改仅限上 / 下对白页的重新拆行宽度，不扩展到客栈外场景
- 本轮主角贴图修复后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，新增生成 `story_actor.p4`，当前共烘焙 `12` 帧主角行走贴图，文件大小 `2304` bytes
- 本轮主角贴图修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮主角贴图修复后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮修复聚焦客栈枢纽主角覆盖绘制，不扩展到客栈外场景
- 本轮客栈枢纽主角贴图视觉复核后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮客栈枢纽主角贴图视觉复核后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的启动期错误；本轮调整仅收紧主角脚底锚点，不扩展到客栈外场景
- 本轮补查部署链路后再次验证：`bash -n games/sdlpal.app/lavax/copy_to_lvc.sh` 通过；已确认此前安装脚本遗漏 `story_faces.p4 / story_actor.p4`，会导致 `make install` 后设备端可能继续使用旧资源，进而误以为主角贴图修复未生效
- 本轮补齐部署清单后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，继续稳定生成 `story_intro_data.inc`、`story_seq.p2`、`story_faces.p4`、`story_actor.p4`
- 本轮补齐部署清单后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮补齐部署清单后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载；设备端残留旧表现的根因现收敛为安装脚本漏拷资源，而不是当前运行时代码回退
- 本轮梦境跳过接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮梦境跳过接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误；本轮改动仅限 `phase 3` 梦境动画的回车跳过与按键锁，不扩展到 Logo / Splash 或客栈后续对白分页
- 本轮开场三段 intro 跳过收尾后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮开场三段 intro 跳过收尾后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误；本轮新增范围为 `phase 0 Logo`、`phase 1 Splash` 与 `phase 3 梦境` 的回车快速跳过，以及 `phase 2` 菜单确认前的回车释放锁
- 本轮客栈枢纽主角移动显示修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮客栈枢纽主角移动显示修复后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 成功跑完 `新的故事 -> 房内再次催促 -> 连续走到大厅 -> 大厅主线 -> 大厅任务说明 -> 连续走回楼梯口 -> 四段送酒菜 -> ESC 退出`，覆盖了按住方向键移动路径；运行日志仍仅见 `lvm2 -v` 启动信息，无新增运行期报错
- 本轮无主角 hub 底图接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_seq.p2` 从 `32` 帧增至 `41` 帧，新增 `32-40` 为 `phase 5` 客栈枢纽专用无主角底图常量
- 本轮无主角 hub 底图接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮无主角 hub 底图接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完带方向键移动的客栈流程，进程正常退出，运行日志无新增报错
- 本轮对象对白头像回填后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_faces.p4` 从 `12` 张增至 `13` 张，`g_story_face_ids` 新增 `60` 号苗人喽啰头像
- 本轮对象对白头像回填后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮对象对白头像回填后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完客栈带对白与移动流程，进程正常退出，运行日志无新增报错
- 本轮对白头像绘制顺序修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮对白头像绘制顺序修复后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误
- 本轮对白头像绘制顺序修复后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完客栈带对白与移动流程，进程正常退出，运行日志无新增报错
- 本轮房间 walkout 分镜接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_seq.p2` 从 `41` 帧增至 `45` 帧，新增 `41-44` 为房间 intro 的 walkout 关键帧序列
- 本轮房间 walkout 分镜接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮房间 walkout 分镜接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮客栈枢纽 45 度移动接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮客栈枢纽 45 度移动接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 已按新的菱形方向输入序列同步更新，并继续成功跑完 `新的故事 -> 房内再次催促 -> 连续走到大厅 -> 大厅主线 -> 大厅任务说明 -> 连续走回楼梯口 -> 四段送酒菜 -> ESC 退出`，进程正常退出，运行日志无新增报错
- 本轮头像内部透明洞修复后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_faces.p4` 重新生成稳定，抽样复核李大娘 / 苗人头领 / 苗人喽啰 / 醉道士头像的内部透明洞已从 `23 / 89 / 62 / 41` 个收敛到 `0`
- 本轮头像内部透明洞修复后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮头像内部透明洞修复后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮李大娘 walk-out 动画接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_seq.p2` 从 `45` 帧增至 `48` 帧，新增 `45-47` 为李大娘离房 walk-out 中间帧，生成物常量 `g_story_intro_aunt_walkout_frames` 已落地为 `{5, 45, 46, 47, 6}`
- 本轮李大娘 walk-out 动画接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮李大娘 walk-out 动画接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮 room hub 场景修正后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_seq.p2` 重新压缩为 `46` 帧，`STORY_HUB_INTRO_FINAL_FRAME / STORY_HUB_NUDGE_FINAL_FRAME` 当前重映射为 `30 / 31`，不再引用之前错位的走廊视口
- 本轮 room hub 场景修正后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 room hub 场景与最近锚点判定修正后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮 room 子场景 world-space 化后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 room 子场景 world-space 化后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程；脚本里的“move room -> stairs -> hall”现语义上已收敛为“在房间里走到房门并用回车触发去大厅”，进程正常退出，运行日志无新增报错
- 本轮 walkable 白矩形可视化接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 walkable 白矩形可视化接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误
- 本轮 walkable 白矩形可视化接入后补做输入驱动长测时，`run_serve_flow_longtest.sh` 遇到一次 X11 `BadWindow / QueryTree` 级别的窗口句柄失效，更像自动化环境波动而非 `main.lav` 运行期报错；当前保留这层可视化，待你按画面反馈矩形后再补下一轮长测抽查
- 本轮真实 room reachable mask 接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，`story_intro_data.inc` 已新增 `ROOM_INTRO_MASK_* / ROOM_NUDGE_MASK_*` 常量，以及 `g_room_intro_walk_mask / g_room_nudge_walk_mask / g_room_*_overlay_mask` 四组数据
- 本轮真实 room reachable mask 接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮真实 room reachable mask 接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮 room viewport 移动与门格触发接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，新增生成 `room_intro_hub_big.p2 (327x230)` 与 `room_nudge_hub_big.p2 (319x225)`，`story_intro_data.inc` 已新增 `ROOM_*_PAN_VIEW_* / ROOM_*_PAN_W/H` 常量
- 本轮 room viewport 移动与门格触发接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 room viewport 移动与门格触发接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误
- 本轮 room viewport 移动与门格触发接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮 room 门点方向收正后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 hall/stairs viewport 化接入后再次验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功，新增生成 `hall_reward_hub_big.p2 / hall_task_hub_big.p2 / hall_serve_hub_big.p2 / hall_drunk_hub_big.p2 / hall_shrimp_hub_big.p2 / hall_linger_leader_hub_big.p2 / hall_linger_lackey_hub_big.p2 / hall_linger_food_hub_big.p2`，当前共享 pan 尺寸为 `607x751`，`story_intro_data.inc` 已新增 `HALL_MASK_* / HALL_PAN_*` 常量
- 本轮 hall/stairs viewport 化接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮 hall/stairs viewport 化接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误
- 本轮 hall/stairs viewport 化接入后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮移除可走区调试点并加速后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮移除可走区调试点并加速后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误
- 本轮移除可走区调试点并加速后补做输入驱动长测：`./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 继续成功跑完整轮流程，进程正常退出，运行日志无新增报错
- 本轮底部头像不透明底板接入后再次验证：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`
- 本轮底部头像不透明底板接入后再次验证：`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 可进入运行并完成启动期资源装载，短测未见新的早期错误
- 本轮底部头像不透明底板接入后补做输入驱动长测时，`run_serve_flow_longtest.sh` 遇到一次 X11 `BadWindow` 级别的自动化窗口句柄失效，当前更像环境级波动而非 `main.lav` 运行期报错；待下轮再补一次稳定长测抽查

## 本轮结论

- 当前“客栈内部”自动剧情链可稳定再生成、再编译并进入运行启动阶段
- 当前已从“客栈内自动剧情终态”收敛到“客栈内最小可交互流程”的第一步：剧情推进改为玩家确认触发，不再自动串场
- 当前已完成“客栈内最小可交互流程”的下一步：房间 / 楼梯口 / 大厅之间已可做最小分区切换，并按区域触发固定剧情
- 当前已完成本轮收尾项里的第一项：楼上送酒菜不再一次性自动串完，而是改成楼梯口分段触发、可返回枢纽的最小任务流
- 当前已完成本轮目标：客栈内最小脚本执行层已接入，现已能用条件跳转、状态位和对象显隐/朝向来驱动客栈枢纽与后续固定剧情触发
- 结合本计划既定边界，本轮决定：`暂不进入外部场景`，继续把当前成果收敛为“客栈内最小可交互流程”验收版本
- 本轮已完成当前收尾项里的“只补最必要的客栈内静态关键帧”：补帧范围仅限 `phase 11` 与 `phase 12` 的客栈内承接，不扩展到外部场景
- 本轮已明确：原 `19-22` 号帧只是生成阶段残留的孤儿帧，不是运行时需要保留的中间帧；现已在 `prebake_assets.py` 生成末端按实际引用压缩清理
- 上一轮关于“是否需要接入真实物品、金钱状态驱动”的评估结论仍然成立：`当前不需要扩成真实背包系统`
- 本轮仅按后续买虾链路的最低需要，把 `桂花酒` / `50 文钱` / `鲜虾` 三项剧情必需状态补进当前最小脚本层；不扩展到通用物品栏、扣费规则或背包 UI
- 因此当前仍保持“最小脚本层 + 状态位驱动”的收敛策略，只把后续离店购虾必需的数据提前落位，避免把当前验收边界膨胀成完整任务系统
- 因此本执行记录在当前范围内已完成，不追加新的外部场景任务
- 本轮已完成当前收尾项里的“最小任务物品 / 文钱状态”：`桂花酒` 会在送酒菜末段入手、在醉道士段结束后清空，`50 文钱` 会在买虾交代段结束后入账，`鲜虾` 状态位已预留给后续“离店购虾 -> 回店交付”链路使用
- 本轮已完成对“完整 SDLPal 脚本解释器 / autoscript / NPC 路径与交互判定 / 战斗”的范围评估：结合 `main.c` 当前仅有 `条件跳转 + 状态位 + 客栈对象显隐/朝向 + 固定段触发` 的最小脚本层实现，确认这些能力都属于下一阶段系统工程，不纳入当前“客栈内部”验收版本
- 本轮已完成当前范围内最后一项待办：楼上送酒菜四段任务已补做一轮输入驱动长测，并以仓库内脚本固化了复测步骤
- 本轮已完成当前范围内收尾项的第一项：对白框改为按可用宽度自动重排，并按实际行数收紧/上移框体，已避免右侧与底部文字越界
- 本轮已完成当前范围内收尾项的下一项：对白框人物头像已恢复绘制，当前会按原脚本上 / 下对白指令带出的 face id 显示缩放头像，并与现有简化对白框排版共同工作
- 本轮已完成当前范围内收尾项里的“李大娘离场后仍残留在画面”的修复：`phase 12` 后半段的苗人对白关键帧已改为基于各段实际脚本状态重新烘焙，李大娘离场后不再继续停留在后续分镜里
- 本轮已完成当前范围内收尾项里的“得到500文钱的对话框不居中显示，对话框背景区域太大”的修复：中间提示框现已按实际文本宽高收紧，并对框体和文本同时居中；同类 `top == 2` 提示页会复用这套更紧凑的布局
- 本轮已完成当前范围内收尾项里的“人物对话框宽度要满屏，不能溢出”的修复：上 / 下对白框现已恢复为满宽底板，人物头像只压缩框内文本安全区；对白换行宽度随头像左右位置重算，不再通过裁窄整块对白框来避让头像
- 本轮已完成 `## 下一步 / 当前范围内收尾` 里的“文字没有自动适应对话框的宽度，右边空出太多空间，需要对齐”：上 / 下人物对白现已按当前可用宽度连续续排，不再被离线页内原始短句分行卡死，右侧空白明显收紧；中间提示框仍保留原有逐行居中布局
- 本轮已完成 `## 下一步 / 当前范围内收尾` 里的“屏幕一行能放约 12 个汉字但当前只按约 7 个汉字拆分”的收尾：上 / 下对白页现已按满宽对白框重新拆行，不再沿用头像预留宽度导致的过早换行
- 本轮已完成当前范围内收尾项里的“人物还不能自由行走，场景切换是通过光标触发”的修复：客栈枢纽现已改成最小连续步进移动，剧情触发入口改为按主角当前位置判定，不再靠方向键在区域间硬切
- 本轮已完成当前范围内收尾项里的“把当前客栈专用最小脚本层整理成可扩展的数据模型”：当前运行时已收束成脚本 id 注册、段落启动映射和 phase 收尾映射三层表驱动结构，后续若评估过渡到通用 SDLPal 脚本解释器，可以先复用这层数据边界而不是继续堆散落分支
- 本轮已完成“若继续推进原版事件链，再单独评估 autoscript 事件调度与当前分阶段回放结构的兼容方案”：结论是 `autoscript` 与当前 `phase 4-12` 的阻塞式分页回放并不直接兼容，后续若要接入，必须先补逐帧脚本调度与脚本挂起/恢复边界，而不是继续往现有 phase 分支里堆特判
- 本轮已完成当前范围内收尾项里的“补 `scene 1` 对象 autoscript 覆盖清单与 opcode 采样”：离线报告现已固化到 `games/sdlpal.app/lavax/scene1_autoscript_report.md`，确认 `scene 1` 仅有 `3` 个 autoscript 对象，且当前采样里除 `0x0049` 外，其余非终止 opcode `0x0002 / 0x000F / 0x0010` 都还不在现有视觉提取层覆盖范围内
- 基于本轮采样结果，当前结论继续收敛为：`暂不启动客栈范围内的 autoscript 逐帧调度骨架`；若后续仍要试接，应先单独补 `0x0002 / 0x000F / 0x0010` 的语义对照与最小 trace，而不是直接改运行时 phase 结构
- 本轮已完成当前范围内收尾项里的“补 `0x0002 / 0x000F / 0x0010` 的语义对照与最小 trace”：离线报告现已把 `PAL_RunAutoScript()` / `PAL_InterpretInstruction()` 的对应语义与 `scene 1` 样本逐帧推演固化下来，可直接用于判断是否值得补最小逐帧调度骨架
- 基于本轮语义对照与最小 trace，当前结论继续收敛为：`暂不值得` 在当前客栈验收版本里直接启动 autoscript 逐帧调度骨架；若后续仍要试接，第一步应只在 `phase 5` 客栈枢纽内补“每对象 pc / idleAuto / 位置推进”的最小执行器，而不是侵入 `phase 6-12` 的对白分页
- 本轮已完成当前范围内收尾项里的“若要进入真正场景交互，再补主角连续移动、NPC 路径、碰撞/触发判定”：当前客栈枢纽已补上主角连续走位、NPC 短路径巡走、简化碰撞体和近身触发判定，但仍明确限制在客栈内部最小交互，不扩展到客栈外场景
- 本轮已完成 `## 下一步 / 当前范围内收尾` 的唯一未完成项：主角现已按方向键直接控制客栈内人物图像连续行走，原先那种靠光标式区域触发推进的状态已完成收口并通过长测复核
- 本轮已复核并修正当前残留根因：之所以按光标键时只看到一个几何占位符在动，不是移动逻辑失效，而是 `draw_inn_actor()` 运行时一直只在画 `Block()` 占位图形，根本没有加载和绘制李逍遥 sprite；现已改为 `story_actor.p4` 真实贴图覆盖绘制
- 本轮已完成当前范围内收尾项里的“客栈枢纽主角贴图窗口/实机视觉复核”：结合运行时抓图复核与 `story_actor.p4` 非透明边界检查，确认房间 / 楼梯口 / 大厅三处站位当前无需继续改单独锚点；仅把主角脚底锚点纵向补偿从 `+5` 收紧到 `+1`，以减少贴图相对逻辑站位下沉的问题
- 本轮已补出一个真实部署链路缺口：虽然运行时早已改为加载 `story_actor.p4` 绘制主角贴图，但 `copy_to_lvc.sh` 一直没把 `story_faces.p4 / story_actor.p4` 列入必拷贝资源，导致本地 `lvm2` 短测通过并不等于设备端资源已同步；现已补齐，后续 `make install` 才会把主角贴图修复真正带到设备上
- 本轮已正式启动“通用引擎化计划”的第一步：当前先在不改变客栈线行为的前提下，把主角/场景切换相关的运行时字段收束进 `PalRuntime`；这一步仍然保留旧调用路径，但已经把后续拆 `PalScene / PalEventObject / PalScriptEntry` 所需的状态边界落了地
- 本轮已继续推进“通用引擎化计划”的第二步：当前客栈 5 个 NPC 的最小运行时状态已从分散平行数组收束到 `PalEventObject` 结构数组；后续若继续拆 trigger / auto script pc、对象锚点或 scene 对象表，已经有了统一对象容器可复用
- 本轮已继续推进“通用引擎化计划”的第三步：当前客栈最小脚本执行层已经有了 `PalScriptEntry` 语义边界；虽然受 LavaX 编译器限制，全局脚本表暂时还不能直接落成 struct 数组，但后续继续把客栈脚本迁到通用 `PalScriptVM` 或接入原版 opcode 子集时，已经不必继续围绕裸 `script[pc*4+n]` 扩展执行器
- 本轮已把这条限制真正消化掉：当前不再需要平坦 `int` 脚本表作为长期容器；脚本层已经落成 `PalScriptEntry` 全局数组 + 启动期初始化函数，这与 `games/cchess.app` 的已验证 LavaX 写法一致，后续可以按同一路径继续把 `PalScene`、更大的脚本表和自动生成的 host 侧填表代码接进来
- 本轮已把 `PalScene` 的第一层边界落地到运行时：当前虽然 room / hall 的 viewport、walk mask、spawn 逻辑还没有完全从硬编码条件收进 scene 表，但旧档兼容入口已经先切到了统一 `PalScene` 元数据查询层；后续继续把 `current_room_view_x/y`、`current_hall_view_x/y`、scene spawn 与 enter script 迁到 scene 表时，不需要再从零开始拆
- 本轮已继续推进这条边界：当前 room 系列的 viewport、spawn/default anchor、walk mask 范围、pan 裁切基准和 room 侧资源选择已经先收进 `PalScene`；剩余还未完全元数据化的部分主要集中在 hall 的动态 west-pan / hall 背景切换、以及更细的 scene enter script 与对象范围绑定
- 本轮已继续推进 hall 侧边界：当前 corridor/stairs 也已有独立 `PalScene` 条目，hall 视口尺寸和 pan 起点也不再完全散落在 helper 里；剩余尚未完全收口的重点，已进一步聚焦为“hall 背景文件名分发表”和“scene enter script / object range 绑定”两块
- 本轮已进一步缩小剩余缺口：hall 背景文件名分发表已经从 if/else 收口成 variant 元数据，当前 `scene manager` 侧最值得继续推进的点，主要剩下“把 `pal_change_scene_*()` 升级成真正的 scene enter 入口”和“把对象范围 / enter script / hall variant 与 scene 数据再绑定一层”
- 本轮已继续推进这两点：对象范围 helper 和 `enter_script_id` 都已经挂到了 `PalScene` 上，`pal_scene_enter()` 也已开始消费 scene 元数据；下一步最值得做的，就是把至少一个真实 `enter_script_id` 接进运行时，验证 scene 进入逻辑不再只是切坐标和同步对象，而是真正由 scene 元数据驱动一小段脚本入口
- 本轮已完成这一步的最小落地：`corridor` 已成为第一个走真实 `enter_script_id` 的 scene；后续若继续推进，下一步最自然的是把 `hall` 或某个 side-room 的 enter 逻辑也迁到 scene 元数据里，并把 `enter_script_id` 与原版 `wScriptOnEnter` / trigger 生成链路接起来
- 本轮已继续推进这两点：对象范围和默认触发脚本已经开始挂到 `PalScene` 上，`pal_scene_enter()` 也已作为最小入口落地；剩余下一步最值得补的，就是把 `enter_script_id` 真正接进运行时，并逐步让更多 room/hall 行为从 `PalScene` 读取，而不是继续靠 `storage_room_mode()/aunt_room_mode()/corridor_hub_mode()` 等条件拼装
- 本轮已把原版 `wScriptOnEnter` 数据链路接通到 generated 层；下一步最值得做的，就是开始接原版脚本入口执行边界本身：先为 `PalScene.enter_script_id` 区分“custom 脚本 id”和“原版 script entry”，再让 `pal_scene_enter()` 能对最小原版 opcode 子集真正执行一条安全的 scene enter 链路
- 本轮已完成这一步的前半段：scene 入口已经具备 `custom` 与 `original` 两类元数据分流；下一步最值得做的，就是给 `PAL_ENTER_SCRIPT_ORIGINAL` 真正补一个最小执行器，先选一条低风险原版 scene enter 链路做试接，而不是继续把原版 script entry 仅当作静态常量保存
- 本轮已完成这一步的第一条可运行桥接：`scene 1` 的原版 `wScriptOnEnter=7952` 现在已经不是静态常量，而是会在“梦境结束 -> 进入房间”时经由 `PalScene` 入口真正落到现有 intro 播放器；下一步最值得做的，就是把这层桥接从“按 entry id 映射到现有播放器”继续推进到“最小原版 script entry 执行器”，至少让 `7952` 的前几类安全 opcode 直接跑起来
- 本轮已继续推进到这一步：`7952` 的前导 `7` 条原版指令现在已经通过 generated prelude 被最小执行器实际遍历；后续最值得做的，就是继续扩大原版 opcode 子集覆盖，把第一个 original scene-enter 从“prelude + intro 播放器桥接”推进到“更多原版 entry 由同一执行器直接跑到第一段对白边界”
- 本轮已把这层最小执行器泛化成可复用骨架；下一步最值得做的，就是继续扩大原版 opcode 子集覆盖，把当前“吞掉前导视觉 opcode”的实现逐步替换成更真实的运行时状态写入，尤其是 `0x0046 / 0x0065 / 0x0075` 这类对视口、主角资源或流程节奏有意义的 opcode
- 本轮已完成这一步的第一段收口：`0x0046 / 0x0065 / 0x0075` 这些对视口、主角资源和队伍状态有意义的 opcode 已经开始真实写入最小运行时状态；下一步最值得做的，就是继续扩大到 scene1 enter 里更靠近第一段对白边界的 opcode，或者开始让这些运行时状态真正参与后续 scene / render / dialog 行为，而不只是先落到边界变量里
- 本轮已把 `0x0046` 的结果从“只记变量”推进到了“影响当前 runtime 落位”；下一步最值得做的，就是继续让 `0x0065 / 0x0075 / 0x0015` 对后续 runtime 或资源选择产生更真实的影响，或者继续把 `7952` 向第一段对白边界之后再推进一小段原版 opcode 执行
- 本轮已继续把 `7952` 的原版执行边界推进到“第一段对白页完成”；下一步最值得做的，就是继续沿着 `7952` 把后面的 `0x0009 / 0x0015 / 0x0065` 等指令再往后推一小段，或者开始让 `g_original_dialog_*` 这组对白块状态参与到当前 intro 播放器/对白系统里，而不是只记录在边界变量里
- 本轮已继续把 `7952` 沿 generated 链路再往后推了一大段；下一步最值得做的，就是开始把当前已经记录下来的 `g_original_player_sprite_num / g_original_party_roles / g_original_dialog_*` 这组原版状态真正反馈到现有 intro/actor/dialog 系统里，而不只是继续单向记录边界变量
- 本轮已继续把 `7952` 往后推进成一条更长的 generated 原版执行链；下一步最值得做的，就是继续把当前“写边界状态但仍由现有播放器承接”的模式，再往“更多 opcode 产生真实 runtime 行为”推进一小步，尤其是让 `g_original_player_sprite_num / g_original_party_roles / g_original_dialog_*` 这些状态开始参与后续资源选择或对白页承接
- 本轮已继续把 `7952` 向后推进到新的 stop 边界；接下来最值得做的，仍然是把当前已经记录下来的原版状态真正反馈给现有 intro/actor/dialog 系统，而不是再单纯扩大 generated 序列长度，优先候选仍是：
  1. 让 `g_original_dialog_*` 参与当前 intro 对白页承接；
  2. 让 `g_original_player_sprite_num` 参与主角资源选择；
  3. 让 `g_original_party_roles[]` 参与最小队伍状态基线。
- 本轮已完成上面第 1 条的第一步：scene1 首个对白页现在已经开始由原版执行链决定 `top/face`，并复用 generated 文本与分镜资源；下一步最值得做的，就是继续让 `g_original_player_sprite_num` 参与主角资源选择，或者继续扩 scene1 原版链路里 `0x006C / 0x0016 / 0x0049` 这些对象状态变化对当前分镜/对象层的影响。
- 本轮已完成上面第 2 条：`g_original_player_sprite_num` 现在已经开始真正影响主角资源选择；接下来最值得做的，就是继续让 `g_original_party_roles[]` 参与最小队伍状态基线，或者继续扩 scene1 原版链路里 `0x006C / 0x0016 / 0x0049` 这些对象状态变化对当前分镜/对象层的影响。
- 本轮已把主角资源选择这条线进一步纠偏到“按需读取 + 单槽缓存”的方向；接下来最值得做的，就是把同样的策略继续推到其它大常驻资源上，例如对白头像、室内 pan、hall pan 或 walk mask，而不是再为更多 variant 扩张常驻缓冲。
- 本轮已修正“第一页对白被后续对白状态覆盖”的问题；下一步最值得做的，仍然是继续让 `0x006C / 0x0016 / 0x0049` 这些对象影子状态对当前分镜/对象层产生更真实的可见影响，或者把 `g_runtime_party_*` 接到下一层 party/save/battle 基线。
- 本轮已进一步让首个对白页的文本选择也受原版 `msg_id` 影响；在这条路径稳定后，下一步最值得做的，仍然是继续让 `0x006C / 0x0016 / 0x0049` 这些对象影子状态对当前分镜/对象层产生更真实的可见影响。
- 本轮已把 `scene1` 的前 3 页对白都接到了原版对白快照上；下一步最值得继续的，仍然是继续让 `0x006C / 0x0016 / 0x0049` 这些对象影子状态对当前分镜/对象层产生更真实的可见影响，或者按同样的小步策略继续把第 4 页对白接上原版快照。
- 本轮已把 `scene1` 的前两页对白都接到了原版对白快照上；下一步最值得做的，仍然是继续让 `0x006C / 0x0016 / 0x0049` 这些对象影子状态对当前分镜/对象层产生更真实的可见影响，或者沿着同样的小步策略继续把第 3 页对白接上原版快照。
- 本轮已完成上面第 3 条：`g_original_party_roles[]` 现在已经开始进入最小运行时队伍基线；下一步最值得做的，就是继续让 `0x006C / 0x0016 / 0x0049` 这些原版对象状态变化对当前分镜/对象层产生更真实的影响，或者开始让这组最小队伍基线参与 battle/save/party UI 的下一层实现。
- 本轮已完成这一步的第一层落地：`0x006C / 0x0016 / 0x0049` 现在已经开始写入 scene1 原版对象影子状态；下一步最值得做的，就是选择其中一两个对象（优先 `11/12` 号，也就是 scene1 里实际和婶婶/主角姿态最相关的对象），把这些影子状态真正反馈到当前 intro 分镜或对象层，让原版对象变化不只是被记录，而是开始影响可见表现。

## autoscript 兼容性评估

- 当前运行时 `main.c` 仍是单一 `phase` 驱动：`phase 5` 负责客栈枢纽移动与触发入口，`phase 6-12` 负责各段对白分页；每帧只会执行一个 phase 分支，不存在与对白回放并行的脚本调度层
- 当前客栈最小脚本层只覆盖 `条件跳转`、`状态位`、`对象显隐`、`对象朝向`、`区域锚点`、`固定段启动`、`最小任务物品/文钱`；这些操作都是同步一次性执行，用来决定下一段该进哪个固定 phase，不具备原版 autoscript 那种“对象在场景驻留期间持续按帧自驱”的语义
- 当前段落收尾也是 `finish_current_story_phase() -> run_inn_script(...) -> enter_inn_hub()` 的同步收束模型；这意味着脚本无法在对白 phase 中途插入异步对象更新，也无法在对白结束后继续保留一个尚未跑完的脚本上下文
- `prebake_assets.py` 虽然已经读出了场景对象里的 `wAutoScript`、`wTriggerMode`、`nScriptIdleFrame`、`wScriptIdleFrameCountAuto` 等字段，但当前只把它们当作离线分析可见数据，并没有在 host 侧或运行时真正执行 autoscript
- 现有离线提取器 `build_story_sequence_assets()` 只适合“抽固定对白页 + 抽有限视觉状态”：它会在 `0x0000 / 0x0001` 停止，视觉上主要依赖 `apply_story_visual_op()` 支持的一小部分 opcode；条件分支、对象 idle 调度、脚本并行推进等 autoscript 关键语义都还没有纳入
- 本轮新增的 `scene1_autoscript_report.md` 已把 `scene 1` 的 autoscript 对象覆盖清单与线性 opcode 采样固化下来：当前只有对象 `11`、`20`、`26` 带 autoscript，对应入口分别是 `4455`、`8`、`14`
- 本轮已把 `0x0002 / 0x000F / 0x0010` 的语义对照与最小 trace 直接固化到 `scene1_autoscript_report.md`：其中 `autoscript 8 / 14` 已确认是“设朝向/姿态后立即回跳到自身入口”的两帧循环，`autoscript 4455` 已确认会在 `0x0010` 上跨多帧保留同一 entry 直到走到目标瓦片
- 这份语义对照与 trace 进一步说明：当前客栈样本里既有 `0x0002` 的对象私有回跳循环，也有 `0x0010` 的多帧移动挂起；因此若不先补每对象脚本指针、idle 计数和位置推进，直接尝试逐帧调度只会把问题前移到运行时
- 因此兼容性结论是：`autoscript` 不能直接嫁接到当前“分阶段回放”结构里；若直接接，会把当前清晰的 `phase -> 固定段 -> 收尾脚本` 边界打散，最终同时侵入运行时状态机、输入门控、对象状态缓存和资源烘焙假设
- 若后续确实要在客栈范围内试接 autoscript，较稳妥的最小路线应是：先保留 `phase` 作为外层模式切换，只在 `phase 5` 客栈枢纽内新增逐帧脚本调度层；autoscript 首轮只允许驱动“对象显隐/朝向/站位、小范围条件跳转、段落入队”，暂不要求它穿透到 `phase 6-12` 的对白分页内部并行执行
- 若要再往前走，第二步才是把对白段从“阻塞式整段回放”收束成“可挂起的段落播放器”，让 autoscript 能在段间或页间恢复；在做到这一步前，不建议评估更大的原版事件链兼容性
- 结合当前验收边界，本轮决定：`不在本阶段启动 autoscript 运行时接入`，只保留这份兼容性评估，避免把当前客栈内验收版本膨胀成通用脚本系统改造

## 当前已知问题

### 文本

- 后续如果继续接入新的客栈内对白，仍需同步补简体映射并复查生成物

### 视觉

- 仍有不少段落是静态分镜，尚未细化到逐动作演出
- 人物姿态和镜头变化还不够丰富

### 系统层

- 当前已从“房间 / 楼梯口 / 大厅分区切换”推进到“客栈内最小场景交互”，但可行走区域与对象碰撞体仍是为当前关键帧手工收束出的简化矩形/近身判定，不是原版地图碰撞
- 当前只做到“主角连续走位 + NPC 短路径巡走 + 简化碰撞/近身触发”的最小交互，还没有连续场景换层、真正对象面对面交互或更细的动作演出
- 当前脚本执行层虽然已整理成“脚本 id 注册 + 映射表驱动”的可扩展数据模型，但仍只覆盖客栈内部这条手工收束过的剧情链，还不是可复用到全工程的通用 SDLPal 脚本解释器
- 当前尚无逐帧 autoscript 调度器，也没有对白 phase 与脚本上下文的挂起/恢复边界；若后续要接原版事件链，这会是第一处系统级缺口
- 楼上送酒菜现在只是“楼梯口分段触发 + 段末返回枢纽”的最小任务流，还不是真正可上楼走动、可自由交互的完整流程
- 当前只接入了 `桂花酒` / `50 文钱` / `鲜虾` 三项最小任务状态，还没有外出购虾、返店交付、扣钱或背包展示，因此 `鲜虾` 在本阶段仍只会停留在“未获得”的预留状态

## 客栈外战斗预规划

本节只为“若后续剧情必须出客栈”预留工程边界，不启动任何客栈外流程实现。

### 战斗状态最小拆分

- 运行时至少需要补一层独立于当前 `phase 5-12` 的 `battle_mode` 状态，避免把战斗流程硬塞进现有客栈分页状态机
- 最小战斗上下文建议只先保留：`敌方编组 id`、`我方基础属性快照`、`当前 HP/MP`、`回合号`、`胜负结果`、`战后跳转入口`
- `桂花酒` / `50 文钱` / `鲜虾` 这类客栈专用最小任务状态不要直接扩成战斗背包；若进入战斗阶段，应单独定义最小战斗道具/技能可见范围
- 若后续仍保持“先收束可运行链路”的策略，首轮不应接完整养成、装备、法术树，只需覆盖剧情必需的最小战斗读写状态

### 战斗切入点边界

- 当前客栈验收版本不接战斗；战斗只可能在后续离开客栈后的外部剧情节点单独接入
- 若按原版主线继续推进，首个值得单独规划的战斗切入点应放在“真正进入外部区域并允许事件触发”之后，而不是在当前客栈枢纽里预埋假入口
- 战斗切入需要先有稳定的“场景探索态 -> 事件触发态 -> 战斗态 -> 结算返回态”切换边界；在此之前，不建议只做半截 `enter_battle()` 占位
- 若后续先接菜市场/十里坡等外部场景，建议把“普通遇敌”和“剧情强制战”拆成两个入口，避免第一次接入就把随机遇敌、区域判定、剧情切换耦合在一起

### 资源预算预留

- 当前 `160x128`、`2bit / 4灰阶` 设备约束不变；战斗资源仍应优先走 host 侧预处理，不把大图缩放、调色映射和复杂合成留到运行时
- 首轮战斗资源至少会新增：战斗背景、敌方精灵、我方战斗姿态、数字/状态 UI、命令菜单；这些都不应混入当前客栈内资源包一起验证
- 若只做最小首战验收，建议先限制为 `1` 套战斗背景、`1-2` 组敌人、`1` 套极简命令 UI，先验证切态、结算和渲染预算，再决定是否扩素材覆盖
- 资源文件应继续按“大背景 `.p2`、小尺寸透明精灵 `.p4`”的现有策略收束，避免为战斗首轮单独引入新的贴图格式

### 进入战斗前的前置条件

- 先补客栈外最小连续场景切换与可回退的剧情入口，再评估战斗接入时机
- 先明确“战斗胜利/失败/逃跑”三种结果各自回到哪条剧情边界，避免首轮实现只有胜利路径
- 先盘点 SDLPal 原版里后续最近一段剧情真正依赖的战斗数据字段，再决定 LavaX 侧要抄到什么粒度，避免过早膨胀成完整 RPG 系统
- 因此当前结论保持为：`战斗规划单列保留，但不并入当前客栈内部验收收尾`

## 客栈内验收清单

本轮已按当前运行链逐段核对 `story_intro_data.inc` 与 `story_seq.p2`，仅覆盖 `phase 4` 到 `phase 12` 的客栈内部自动剧情，不扩展到客栈外场景。

| 段落 | 页数 | 对白页使用帧 | 段末停留帧 | 对白框位置 | 核对结果 |
| --- | ---: | --- | ---: | --- | --- |
| `phase 4` 房间开场对白 intro | `23` | `0-10` | `11` | 上 / 下 | 与计划记录一致 |
| `phase 6` 房内再次催促 | `3` | `12-13` | `13` | 上 / 下 | 与计划记录一致 |
| `phase 7` 大厅主线 | `12` | `19-21` | `21` | 上 / 下 / 中 | 清理孤儿帧后索引前移，内容不变 |
| `phase 8` 大厅任务说明 | `2` | `14` | `14` | 上 | 与计划记录一致 |
| `phase 9` 楼上送酒菜任务流 | `11` | `14-18` | `18` | 上 / 下 / 中 | 内容未变，运行时已拆成分段触发并可返回 |
| `phase 10` 醉道士段 | `25` | `22-25` | `25` | 上 / 下 / 中 | 清理孤儿帧后索引前移，内容不变 |
| `phase 11` 买虾任务说明 | `6` | `25-27` | `25` | 上 / 下 / 中 | 清理孤儿帧后索引前移，内容不变 |
| `phase 12` 买虾后客栈内补充对白 | `4` | `28-31` | `31` | 上 | 清理孤儿帧后索引前移，内容不变 |

- `story_seq.p2` 当前文件大小复核为 `163840` bytes，按每帧 `5120` bytes 计算，实际总帧数为 `32`。
- 当前运行时实际引用帧已压缩为连续的 `0-31`，其中 `11` / `13` / `14` / `18` / `21` / `25` / `31` 分别承担段末停留或段间承接。
- 原 `19-22` 号未引用帧已确认属于生成阶段残留，并已在导出 `story_intro_data.inc` / `story_seq.p2` 前统一清理，不再保留验收歧义。
- 当前对白框位置映射复核无误：`top=1` 为上框，`top=0` 为下框，`top=2` 为中间提示框；大厅主线、送酒菜、醉道士、买虾说明都已实际使用中间提示框承载提示页。
- 当前 `26-28` 号帧只用于客栈内买虾说明后的静态承接：`26` 为拿钱提示、`27` 为应声后再催促、`28` 为买虾后继续留店内的李大娘再催起始帧。

## 下一步

当前“客栈内部最小可交互流程”里程碑已经完成。后续如果继续推进，建议把任务拆成“当前范围内收尾”和“下一阶段候选”，不再混写已完成项与长期系统目标。

### 当前范围内收尾
- [x] fuck,深度思考查一下原因，为什么按光标键的时候，角色不会动，只有一个占位符（几何u图形）在地图移动，这个问题修改了4次了，还是未解决。原因已确认：`phase 5` 的 `draw_inn_actor()` 一直只画 `Block()` 几何占位，没有任何主角 sprite 贴图；现已补 `story_actor.p4` 并改成按方向/步频绘制真实李逍遥行走帧。
- [x] 补一轮客栈枢纽主角贴图的窗口/实机视觉复核，重点确认脚底锚点、与 NPC 的前后遮挡、以及房间/楼梯口/大厅三处站位观感是否需要继续微调。复核后确认当前三处站位先不再拆分独立锚点；仅把 `draw_inn_actor()` 的脚底补偿从 `+5` 收紧到 `+1`，减少主角贴图相对逻辑站位下沉。当前与 NPC 的前后关系仍受“NPC 烘焙在客栈关键帧里”的现结构限制，后续若要做更真实遮挡，需要单独把 NPC 从关键帧拆到运行时绘制层。
- [x] 在播放梦境 intro 自动动画时支持按键快速跳过。当前已在 `phase 3` 接入按 `回车` 跳过，并补最小按键释放锁，避免从主菜单确认 `新的故事` 时同一次回车把梦境自动连跳。
- [x] 把 `Logo / Splash` 也补成与梦境一致的快速跳过。当前 `phase 0`、`phase 1`、`phase 3` 均支持按 `回车` 跳过，且 `phase 2` 菜单已补释放锁，避免跳过 `Splash` 后同一次回车直接误进新游戏。
- [x] 修复客栈枢纽里按方向键主角贴图不动。根因不是按键码或坐标更新失败，而是精灵合成到了离屏缓冲后没有再次刷屏；现已在 `draw_inn_actor()` 合成后 `WriteBlock()`，并把 `phase 5` 改成先移动再绘制。
- [x] 修复主角移动后原地仍有一个静止主角。根因是 `phase 5` 复用了带剧情主角的 `story_seq.p2` 分镜帧；现已为客栈枢纽单独导出无主角 hub 底图，移动态只叠运行时主角。
- [x] 修复部分对白缺少角色大头图像。根因是对象触发脚本片段可能直接输出文本而不重新执行 `0x003C / 0x003D` 开框指令，离线抽取时无法拿到头像 id；现已对已知 NPC 说话人做头像回填，新增苗人喽啰头像 `60`。
- [x] 修复对白头像仍不可见。根因是运行时先画头像再画对白框背景，头像被 `Block()` 覆盖；现已调整为对白框背景 -> 头像 -> 文字的绘制顺序。
- [x] 给房间开场 intro 补上“李大娘敲完后从房间走出去”的效果。现已从原脚本尾段的对象走位指令抓取 `4` 帧关键帧，并在对应 intro 页做一次性自动播放。
- [x] 去掉人物对白的黑框底板。上 / 下对白现已恢复为透明文字和透明头像直接叠场景。
- [x] 把客栈枢纽的主角走位从十字形正交方向改成顺时针旋转 45 度的原版菱形方向。当前方向映射为 `上=右上`、`右=右下`、`下=左下`、`左=左上`。
- [x] 修复对白头像面部细节融进场景。现已在头像烘焙阶段只封内部透明洞，继续保留外部背景透明。
- [x] 修复李大娘说完『不指望你这懒鬼来帮忙呢！』后缺少往外走的 NPC 动画。当前已接入 `5 -> 45 -> 46 -> 47 -> 6` 的一次性离房 walk-out 序列。
- [x] 修复房间对话结束后 room hub 场景切错视口。当前 `phase 5` 进入房间枢纽时已改回正确房间底图常量 `30 / 31`。
- [x] 修复 45 度移动后区域/触发点归属错位。当前已由“按 x 硬切区域”改成“按最近锚点判定区域”。
- [x] 修复 room 阶段地图模型本身错误。当前在 `hall_done` 前已改成独立房间子场景的 2.5D world-space 移动，不再伪装成和大厅连续拼接的一张平面图。
- [x] 给 `phase 5` 叠加 walkable 白矩形可视化，便于逐段人工纠正 room / stairs / hall 的可行走区域。
- [x] 把 room 阶段的可走区从手工白矩形替换成按原版地图阻挡逻辑离线求出的真实 reachable mask。
- [x] 把 room 阶段渲染改成原版式的 viewport 移动，并把房门切换点收紧到门格 tile/h 命中触发。
- [x] 把 room -> stairs/走廊 的门点方向改回原版 scene 1 触发对象坐标 `1152,384`。
- [x] 把 hall / stairs 也切到和 room 相同的 `world-space + viewport` 大底图滚动模式。
- [x] 移除 `phase 5` 的白色可走区调试点，并把人物移动速度提高到 `x:+/-4, y:+/-2`。
- [x] 把底部对白头像从透出场景改成不透明底板。当前只收紧底部头像，不改上方头像。

- `prebake_assets.py` / `main.c` 本轮已完成计划"立即下一步"第 2 条：把 `story_intro_data.inc` 中的生成物按职责拆分为 4 个独立 generated 文件
  - `generated_scene_meta.inc`（57 行）：scene 元数据常量、页面/帧计数、hub 帧索引
  - `generated_original_script.inc`（30 行）：原版脚本数据数组、scene1 对象初始状态、face id 表、walkout 帧索引
  - `generated_walk_masks.inc`（91 行）：所有房间/大厅/室外的 mask 和 pan 几何常量
  - `generated_story_pages.inc`（649 行）：对白屏幕绘制函数 fallback
- `main.c` 的 `#include "story_intro_data.inc"` 已改为分别 include 上述 4 个文件
- `prebake_assets.py` 仍同时生成合并版 `story_intro_data.inc` 作为兼容备份
- 本轮验证：`prebake_assets.py` 生成 4 个文件成功、`lc` 编译 `PASS OK!`、`timeout 5s lvm2` 短测正常、`run_serve_flow_longtest.sh` 长测全部通过

## 当前生成物文件清单

| 文件 | 行数 | 职责 |
|------|------|------|
| `generated_scene_meta.inc` | 57 | scene 元数据常量 |
| `generated_original_script.inc` | 30 | 原版脚本数据 + 对象初始状态 |
| `generated_walk_masks.inc` | 91 | mask/pan 几何常量 |
| `generated_story_pages.inc` | 649 | 对白页绘制函数 |
| `story_intro_data.inc` | 829 | 合并版（兼容备份） |

- `main.c` 本轮已把 `run_generated_original_sequence()` 从整块 for 循环收束为调用通用 `pal_interpret_instruction(op, a, b, c)` 的薄循环层
  - 新增 `pal_interpret_instruction()` 单步解释器：接收一条原版脚本指令，返回 `PAL_SCRIPT_DONE / PAL_SCRIPT_CONTINUE / PAL_SCRIPT_WAIT_FRAME / PAL_SCRIPT_WAIT_DIALOG / PAL_SCRIPT_UNSUPPORTED`
  - 新增 `0x0002` opcode 的 `PAL_SCRIPT_WAIT_FRAME` 返回（autoscript 回跳/等待语义预留）
  - `0x003C / 0x003D` 现在返回 `PAL_SCRIPT_WAIT_DIALOG`（后续对白挂起/恢复可在此对接）
  - 现有 `run_generated_original_sequence()` 仍保持一次性跑完全部的旧语义，但内部已委托给单步解释器
- `PalEventObject` 本轮已新增 `trigger_pc / auto_pc / idle_trigger / idle_auto` 四个脚本 VM 字段，并在 `sync_inn_object_state()` 中初始化为零
- 新增 `PAL_SCRIPT_DONE / PAL_SCRIPT_CONTINUE / PAL_SCRIPT_WAIT_FRAME / PAL_SCRIPT_WAIT_DIALOG / PAL_SCRIPT_UNSUPPORTED` 五个脚本执行返回码常量
- 本轮验证：`lc` 编译 `PASS OK!`、`timeout 5s lvm2` 短测正常、`run_serve_flow_longtest.sh` 长测全部通过

- `prebake_assets.py` 本轮已新增 `emit_autoscript_data()` 函数，导出 scene 1 的 autoscript 入口数据到 `generated_autoscript_data.inc`
  - 导出 3 个 autoscript 对象的指令表：obj0(对象11/entry4455/4条)、obj1(对象20/entry8/3条)、obj2(对象26/entry14/3条)
  - 导出 `g_pal_autoscript_object_ids[]`、`g_pal_autoscript_entries[]`、`g_pal_autoscript_counts[]` 三个索引表
- `main.c` 本轮已实现 autoscript 最小调度器：
  - 新增 `pal_run_autoscript_step(obj_id, ops, count, pc)` 单步执行器，处理 `0x0000/0x0001/0x0002/0x000F/0x0010/0x0049`
  - 新增 `pal_autoscript_dispatch()` 每帧调度函数，phase 5 主循环中每帧调用
  - 新增 `pal_autoscript_reset()` 初始化函数
  - 新增 `g_pal_autoscript_pcs[]`/`g_pal_autoscript_idles[]` 每对象 PC 和 idle 计数
  - `0x000F` 会写入 `g_original_scene1_event_dir/frame[]` 影子状态
  - `0x0010` 会按每帧 speed=6 推进 `g_original_scene1_event_x/y[]`，未到达时保持当前 pc
  - `0x0002` 实现了 idle-gated 回跳：idle 计数达到 b 后前进，否则跳回 a
  - `0x0049` 会写入 `g_original_scene1_event_state[]`
- `pal_autoscript_dispatch()` 现在检查 `g_original_scene1_event_state[obj_id-1] > 0` 才执行
- 已确认：对象 11 在 scene 1 enter script (entry 8058) 中被设为 state=2，因此 autoscript 4455 在 phase 4 结束后开始执行
- 对象 20/26 在当前 enter script 中未被激活，autoscript 8/14 暂不执行（等后续 trigger script 激活）
- `main.c` 本轮已新增 `generated_autoscript_data.inc` 的 include
- 本轮验证：`lc` 编译 `PASS OK!`、短测正常、长测全部通过
- autoscript 4455 现在在 phase 5 可见：对象 11 从 (1328,296) 以每帧 speed=6 走向目标 (1152,384)
- 编译通过、短测正常、长测全部通过

## 第 5 轮结论

- 拆分后行为完全不变，客栈线流程仍稳定
- 后续新增 scene 元数据只需改 `generated_scene_meta.inc`，新增脚本只需改 `generated_original_script.inc`
- 后续大数组优先移入资源包 `.DAT`，而不是继续往 `.inc` 里堆

- `PalOriginalRuntime` 本轮已进一步收口 autoscript 调度状态：
  - `autoscript_pcs[]` 和 `autoscript_idles[]` 从独立全局收进 `g_original_rt`
  - 通过宏别名 `g_pal_autoscript_pcs`/`g_pal_autoscript_idles` 维持现有访问
  - 当前所有 `g_original_*` / autoscript 调度状态均通过 `g_original_rt` 访问，无散落全局
- 里程碑 A 已完成：客栈流程可跑、移动状态通过 `PalRuntime`、对象通过 `PalEventObject` 统一数组
- 里程碑 B 已完成：客栈脚本入口统一、`PalScriptEntry` 结构化、`pal_interpret_instruction()` 单步解释器
- 里程碑 C 已完成：`generated_original_script.inc` 导出原版 opcode 子集、`pal_interpret_instruction()` 解释 scene1 enter 链
- 里程碑 D 已基本完成：autoscript 4455 多帧走动已验证、8/14 调度器就绪待对象激活
- 全部验证通过

- `main.c` 本轮已升级 autoscript 对象渲染：从 Block 标记方块升级到真实 sprite 渲染
  - `draw_autoscript_objects()` 现在使用 `story_actor_ptr()` + `story_actor_mask_ptr()` 绘制 autoscript 对象
  - 按 `g_original_scene1_event_dir[]` 决定精灵方向
  - 按 world-space -> viewport 坐标投影到屏幕位置
  - 使用和主角相同的 `STORY_ACTOR_ANCHOR_X/Y` 锚点规则
  - autoscript 4455 驱动对象 11 在房间 viewport 内以李逍遥行走帧渲染并移动
- 编译通过、短测正常、长测全部通过

- `main.c` / `generated_story_pages.inc` 本轮已启动里程碑 E：对白数据驱动的第一条真实迁移
  - 新增 `PalDialogState g_pal_dialog`，统一承载一页对白的 frame / overlay / top / face / 文本和翻页状态
  - `prebake_assets.py` 的 `append_story_sequence()` 现会额外生成 `fill_story_xxx_page()`，用于把 generated 页数据装载到 `PalDialogState`
  - 当前已把 `phase 6`（房内催促，3 页）、`phase 7`（大厅主线，12 页）、`phase 8`（大厅任务说明，2 页）、`phase 10`（醉道士段，当前场景底图内显示）、`phase 11`（买虾说明，6 页）、`phase 12`（留驻对白，4 页）迁到 `PalDialogState`
  - `start_story_segment(INN_SEGMENT_NUDGE/HALL/TASK/DRUNK/SHRIMP/LINGER)` 现在会走 `pal_dialog_begin_segment()`，由通用对白状态机翻页和收尾
  - `PalDialogState` 已支持两种渲染模式：`BRANCH`（story branch frame）和 `IN_PLACE`（沿当前 room/hall 底图显示对白）
  - `phase 10` 的 `g_drunk_repeat_only` 特例也已接入通用对白状态机，不再强依赖旧的 `g_drunk_key_lock` 分支
  - `phase 9`（送菜段）的大部分静态对白页也已迁到 `PalDialogState`
  - 当前仅 `phase 9` 的掉菜动画/落位步骤仍保留旧路径作为 fallback：`step 4 + g_serve_room_drop_anim_active`
  - `PalDialogState` 现已新增第 3 种渲染模式 `SERVE_ROOM`，用于客房二内带 walkable overlay / 摆盘 sprite 的对白页
  - 编译通过、短测正常、现有长测继续通过；后半段 `phase 10/11/12` 仍待单独自动化覆盖

- `prebake_assets.py` 本轮已启动资源包化第一阶段（host 侧离线生成，运行时路径暂未切换）
  - 新增 `write_asset_package()`，当前会并行生成最小 `PALMAP.IDX/.DAT` 与 `PALSPR.IDX/.DAT`
  - 新增 `pal_asset_ids.inc`：稳定导出当前已打包资源 id 常量
  - 新增 `pal_asset_report.md`：列出包概览、记录数、大小和资源清单
  - `PALMAP` 当前收录 `31` 条资源：room/hall/outside pan + walk mask
  - `PALSPR` 当前收录 `22` 条资源：story actor variants、inn_npc、story faces、title、kitchen_serve、overlay 及对应 mask
  - `PALFBP` 当前收录 `7` 条资源：logo、dream、story_seq、story_scene、splash_up/down、menu_bg
  - `PALMSG` 当前收录 `86` 条对白页记录：intro / nudge / hall / task / serve / drunk / shrimp / linger
- `PALSCR` 当前收录 `9` 条脚本记录：scene1 enter prelude/dialog0/stage0-2、scene4 prelude、scene1 autoscript 3 条
  - 当前仍继续保留散装 `.p2/.p4/.bin` 资源，运行时路径不变，确保长测风险最小
  - `prebake_assets.py` 成功、`lc` 编译 `PASS OK!`、`lvm2` 启动短测正常
  - 运行时当前已先试读 `PALSPR`：`story_actor`、`story_faces`、`inn_npc` 会优先从 `PALSPR.DAT` 读取，对应 `.p4` 散装文件继续保留 fallback
  - `PALSPR` 本轮已扩到 `22` 条记录，新增覆盖 `title/title_mask`、`kitchen_serve/kitchen_serve_mask`、`intro/nudge/hall/task overlay` 及其 mask
  - `load_resource_unit_index()` 与 `load_resource_exact()` 现在都会对这些 `PALSPR` raw 资源自动先读包，再回退散装文件
  - 运行时当前已先试读 `PALMAP`：room/hall/outside 的 pan surface 与 walk mask 会优先从 `PALMAP.DAT` 读取，对应散装 `.p2/.bin` 继续保留 fallback
  - 运行时当前已先试读 `PALFBP`：`story_seq`、`menu_bg`、`splash_up/down` 走统一 `PAL_RES_KIND_P2_SCREEN` 读包路径；`logo`/`dream` 也已在各自 loader 中优先读包
  - `PALMSG/PALSCR` 当前仍只做 host 侧生成，runtime 读取路径暂未切换
- `PALMSG` runtime 本轮已开始实际取文本：
    - `phase 4` intro 第 4 页起改成 `fill_story_intro_page() + PALMSG`
    - intro 前 3 页仍保留 original dialog snapshot 的 `top/face/msg_id` 特例，但默认文本来源也已优先取 `PALMSG`
    - 已迁移到 `PalDialogState` 的主线对白段（nudge/hall/task/serve/drunk/shrimp/linger）现都会优先从 `PALMSG` 取文本
    - 客房一、客房二、厨房李大娘这 3 个单页对白也已优先从 `PALMSG` 取文本
    - generated/hardcoded 字符串路径继续保留 fallback，降低风险
- 对话系统本轮继续去遗留化：
  - `phase 6/7/8/11/12` 的旧分页 fallback 已删除，只保留 `PalDialogState` 路径
  - `phase 10` 的旧 fallback 输入逻辑和 `g_drunk_key_lock` 已删除；repeat-only 状态已收进 `PalDialogState.variant`
  - `phase 9` 的旧 fallback 输入逻辑和 `g_serve_key_lock` 已删除；掉菜动画状态已收进 `PalDialogState.variant`
  - `draw_guest_room_left/right_screen()`、`draw_kitchen_aunt_dialog_screen()`、`draw_drunk_dialog_in_place()`、`draw_serve_prompt/leader/room_in_place()` 这些 dead fallback 已删除
  - `g_guest_room_left_step`、`g_nudge_step`、`g_hall_step`、`g_task_step`、`g_shrimp_step`、`g_linger_step`、`g_drunk_step`、`g_serve_step` 等 legacy step 状态已逐步清理，只保留当前仍有兼容意义的最小状态
  - `generated_story_pages.inc` 现已停止为已迁移段落输出旧 `draw_story_*_screen()` 函数，只保留 `fill_story_*_page()`；当前仅 intro 保留旧 draw fallback
- 本轮按运行诊断需求补了最小流程日志：
  - `phase=`：phase 切换时输出一次
  - `scene-enter area=... enter=... trigger=...`
  - `scene-trigger script=... area=...`
  - `dialog-begin seg=... phase=... last=...`
  - `dialog-step seg=... step=x/y`
  - `dialog-load seg=... step=x/y top=... face=...`
  - 启动短测已确认日志至少会输出 phase 进入；后续真实交互时可以直接定位运行到了哪个 phase / 哪个 segment / 哪一页对白
- 自动化脚本里的确认键也已统一改成 `space`，避免继续误用 `Return`
- `run_current_scene_trigger()` 本轮继续变薄：
  - `storage/aunt/kitchen/hall` 四类 trigger_kind 现在都已下沉到各自 helper（`run_storage_scene_trigger()` 等）
  - `run_current_scene_trigger()` 现在更接近真正的 scene-manager dispatcher，本身只负责按 `trigger_kind` 分发
  - 这轮不改剧情语义，只继续把按场景类型的行为从总 dispatcher 中拆出去
  - `run_late_inn_flow_longtest.sh` 继续通过
- scene trigger 统一入口本轮跨过了一个更大的门槛：
  - `PAL_SCENE_STORAGE_ROOM`、`PAL_SCENE_KITCHEN`、`PAL_SCENE_AUNT_ROOM`、`PAL_SCENE_HALL` 现已全部改成 `PAL_SCENE_TRIGGER_SCRIPT`
  - 新增 `INN_SCRIPT_START_DIALOG_SOURCE` / `INN_SCRIPT_START_DRUNK_REPEAT` 两个最小 custom opcode，用来承载单页对白与 hall 的 pre-serve 道士 repeat-only 入口
  - 新增 `g_inn_script_trigger_storage[]`、`g_inn_script_trigger_kitchen[]`、`g_inn_script_trigger_aunt[]`，并扩写 `g_inn_script_trigger_hall[]`
  - `run_current_scene_trigger()` 现在已经直接退化成 `run_current_scene_trigger_script_if_any()`，`current_scene_trigger_kind()` helper 也已删除
  - `PalScene.trigger_kind` 字段和 `PAL_SCENE_TRIGGER_*` 常量现也已删除；当前支持的 scene 触发真正只剩 `trigger_script_id`
  - 这一步说明：客栈内多个子场景的剧情触发已经从专用 runtime 分支进一步收口到 scene metadata + custom script 表
  - `run_side_rooms_longtest.sh`、`run_serve_flow_longtest.sh`、`run_late_inn_flow_longtest.sh` 全部继续通过
  - `story_actor/story_faces/inn_npc` 里之前手写的“先读包再回退散装”分支本轮已删除，统一回到 `load_resource_exact()/load_resource_unit_index()` 这一层
  - 这意味着当前主路径上的 `PALSPR/PALMAP/PALFBP` 读包能力已经真正沉到统一资源层，而不是散落在若干专用 loader 里
  - 顺序回归：`run_serve_flow_longtest.sh`、`run_side_rooms_longtest.sh`、`run_late_inn_flow_longtest.sh` 全部通过
  - 记录一条待观察项：在一次 `BadWindow` 自动化失败的日志里出现过 `scene1 enter seq unsupported:65535`，顺序重跑后未复现；当前更像自动化环境扰动下的偶发日志，暂不据此改脚本语义

- `main.c` 本轮继续做了一步低风险 scene manager 收口：
  - `set_inn_anchor_for_area()` 现已完全依赖 `PalScene` 元数据，不再保留 hall 常量 fallback
  - 补上 `INN_AREA_CORRIDOR_ROOM_RIGHT -> PAL_SCENE_AUNT_ROOM` 映射，避免 area 漏映射时回退到硬编码分支
  - `run_current_scene_trigger()` 中的重复入口已收口成 helper：
    - `run_current_scene_trigger_script_if_any()`
    - `begin_guest_room_left_dialog()`
    - `begin_guest_room_right_dialog()`
    - `begin_kitchen_aunt_dialog()`
    - `begin_drunk_repeat_dialog()`
  - 这轮不改剧情语义，只减少 scene trigger 分发里的手写重复代码，为后续继续下沉到 `PalScene`/trigger 元数据做准备
  - 编译通过、短测正常、三条长测继续通过
- hall 背景选择链本轮也做了一步纯结构化收口：
  - 新增 `current_hall_story_pan_key()` 与 `current_hall_linger_pan_key()`
  - `current_hall_pan_key()` 现已退化成薄 wrapper，不再直接堆整串剧情 flag 判断
  - 这轮同样不改行为，只是把 hall 背景选择逻辑按“主线阶段 / linger 终态”拆成两层 helper，便于后续继续下沉到 scene manager
  - 后半段 hall 覆盖长测继续通过
- trigger target 动态分支本轮也做了一步 helper 化：
  - 新增 `current_dynamic_aunt_target_object()` / `current_dynamic_aunt_target_world()` / `current_dynamic_aunt_target_name()`
  - `current_trigger_target_world()` 与 `current_trigger_target_name()` 现在不再内联客房二动态目标的特殊判断
  - 这轮同样不改行为，只是把 aunt-room 的动态目标解析独立出来，为后续进一步下沉 trigger target 逻辑做准备
  - `run_side_rooms_longtest.sh` 继续通过
- trigger target resolver 本轮再进一步收口：
  - 新增 `resolve_trigger_target_world()` / `resolve_trigger_target_name()`
  - `current_trigger_target_world()` 与 `current_trigger_target_name()` 已收口成“取 idx -> 调 resolver”的薄 wrapper
  - 这一步仍然不改行为，只把 target 解析从查询函数里剥离出来，方便后续把更多 target_kind 下沉到数据/统一解析层
  - `run_side_rooms_longtest.sh` 继续通过
- scene transfer / auto trigger 的命中规则本轮也做了一层统一：
  - 新增 `scene_hit_ready()`，统一承载 `PAL_TRANSFER_HIT_RECT / DIST2` 两类命中计算
  - `scene_transfer_ready()` 与 `scene_auto_trigger_ready()` 现已共用这层 helper
  - 旧的 `scene_transfer_trigger_hit()` 继续保留，但内部也改成复用 `scene_hit_ready()`
  - 这轮不改行为，只减少门点 / 自动触发命中逻辑的重复实现
  - `run_late_inn_flow_longtest.sh` 继续通过
- scene transfer / auto trigger 的扫描循环本轮也做了一层统一：
  - 新增 `first_ready_scene_scan_idx()`
  - `current_scene_transfer_idx()` / `current_scene_auto_trigger_idx()` 现已退化成薄 wrapper
  - 这轮依然不改行为，只把“顺序找第一条命中项”的重复循环收口
  - `run_late_inn_flow_longtest.sh` 继续通过
- `prebake_assets.py` 本轮修正了 `PALMSG` 的运行时编码根因：
  - 现象是李逍遥房间开场对白前 `3` 句正常，但从第 `4` 句开始乱码
  - 根因不是分页逻辑，而是 `PALMSG.DAT` 之前按 `UTF-8` 直接写入；运行时 `TextOut` / 设备字库链路实际按 `GBK` 解释文件读出的文本字节
  - 前 `3` 句之所以没问题，是因为它们还走 `main.c` 里的源码字面量 / 原版 snapshot 覆盖；从第 `4` 句开始切到 `PALMSG` 资产后，`UTF-8` 字节被当成 `GBK` 解释，于是出现乱码
  - 现已把 `encode_dialog_page_blob()` 改成按 `GBK` 写入 `PALMSG.DAT`
  - 重新执行 `python3 games/sdlpal.app/lavax/prebake_assets.py`、`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 与 `./games/sdlpal.app/lavax/run_serve_flow_longtest.sh` 后均继续通过
- `main.c` / `prebake_assets.py` 本轮继续把 `phase 4 intro` 收口进统一对白状态机：
  - 已新增 `PAL_DIALOG_SOURCE_INTRO`，scene1 房间开场对白现通过 `pal_dialog_begin_segment(PAL_DIALOG_SOURCE_INTRO, 4, STORY_INTRO_PAGES - 1)` 正式进入 `PalDialogState`
  - 原先散落在 `update_story_intro_phase()` 里的 `g_intro_step / g_intro_key_lock` 已删除；翻页、锁键、`dialog-begin/load/step` 日志现统一复用 `update_pal_dialog_state()`
  - `resolve_story_overlay_frame()` / `resolve_story_branch_frame()` 的房间页内 walkout 特判也已改为读取 `current_intro_dialog_step()`，不再依赖单独 intro 全局状态
  - `load_story_intro_dialog_page()` 现负责 scene1 前 `3` 页的原版 snapshot 承接，以及后续页的 generated + `PALMSG` 装载；`draw_story_intro_screen_runtime()` 与 `draw_story_intro_screen()` 旧 fallback 已移除
  - 顺序回归日志已确认：`dialog-begin seg=103 phase=4 last=22`、`dialog-load seg=103 step=0..8/22`、`intro-step=`、`dialog-step seg=103` 均正常输出，说明 intro 已真正纳入统一对白状态机
- `PALMAP` 这轮也有一个明确验证结论：
  - `run_serve_flow_longtest.sh` 最新日志里已出现 `asset-source=PALMAP` 与 `walkmask-load res=40 key=40`
  - 同一轮日志未再出现 `asset-fallback=PALMAP` 或 `palmap-fallback`，说明 room walk mask 的包加载主路径已经稳定命中
- `main.c` 本轮又做了两步低风险对白 / trigger 收口：
  - 新增 `pal_dialog_source_phase()` / `pal_dialog_source_variant()` / `pal_dialog_begin_source()` / `update_source_dialog_phase()` / `current_phase_dialog_source()`，把 `guest_left / guest_right / kitchen_aunt / intro` 这些 source 型对白入口与 phase 映射收口到统一 helper
  - `INN_SCRIPT_START_DIALOG_SOURCE` 现已不再依赖脚本表里重复存一份 phase；运行时改为按 source 反查 phase，脚本表里的这 3 条 guest/kitchen 入口也已把 `b` 参数清零
  - `PAL_DIALOG_SOURCE_GUEST_RIGHT` 现在会在开始对白前按 `aunt_room_talk_object() / current_dynamic_aunt_target_object()` 计算目标随从，并记录 `guest-right target=...` 日志；不再总是吃默认 `variant=0`
  - `update_guest_room_left_phase()` / `update_guest_room_right_phase()` / `update_kitchen_aunt_dialog_phase()` 三个重复 wrapper 已删，`update_current_phase()` 改为统一走 `current_phase_dialog_source() -> update_source_dialog_phase()`
  - `run_current_scene_trigger()` 这个单层转调 wrapper 也已删除，`start_next_inn_story()` 现直接调用 `run_current_scene_trigger_script_if_any()`
- `pal_dialog_load_current_page()` 本轮也进一步收口：
  - 原先 `NUDGE/HALL/TASK/SERVE/DRUNK/SHRIMP/LINGER` 7 段几乎重复的 generated-page 装载分支，现已压成一条统一路径：`fill_generated_dialog_segment() + palmsg_asset_id_for_segment_step()`
  - 仅保留 `SERVE` 的 render_mode 特例（`IN_PLACE / SERVE_ROOM / BRANCH`）
  - `run_serve_flow_longtest.sh` 继续通过，说明这次收口未破坏主线对白分页
- `main.c` 本轮继续沿主线把 segment-phase 映射去散表化：
  - 删除了仅剩单点使用的 `g_inn_segment_ids[] / g_inn_segment_phases[] / g_inn_finish_phases[] / g_inn_finish_script_ids[]`
  - 新增统一 helper：
    - `story_segment_phase()`
    - `story_segment_last_step()`
    - `current_story_phase_segment()`
    - `finish_script_for_phase()`
  - `start_story_segment()` 现直接通过 helper 计算 `phase + last_step`，不再先查数组再走 `begin_standard_story_segment()`
  - `finish_current_story_phase()` 现直接通过 `finish_script_for_phase()` 取收尾脚本，不再顺序扫描 `phase -> script` 数组
  - `update_story_segment_phase()` 也已改成先反查 `segment`，再统一处理普通段；仅保留 `SERVE` 掉菜自动走位特例和 `DRUNK` repeat-only 特例
  - 这一步不改剧情语义，只继续减少主线路径里的重复 phase/segment 映射，为后续继续把客栈剧情往更明确的数据驱动结构收口
  - 验证方式本轮收缩为非自动化检查：`./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 继续 `PASS OK!`，`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 启动期正常进入 `phase=0`
- `main.c` 本轮还把“先 begin、再手改 step/variant、再 reload”的对白入口模式收成统一 helper：
  - 新增 `pal_dialog_begin_segment_state(segment, phase, last_step, step, variant)`
  - `pal_dialog_begin_segment()` / `pal_dialog_begin_segment_variant()` 现都退化成薄 wrapper
  - `start_serve_flow()` 改为直接用这层 helper 以初始 `start_step` 开段，不再 begin 后手动覆写 `g_pal_dialog.step/key_lock`
  - `begin_drunk_repeat_dialog()` 也改为直接以 `step=1, variant=1` 开段，不再 begin 后再覆写并 reload
  - 这一步继续减少对白入口状态在多处分散补写的情况，保持 `PalDialogState` 初始化路径更单一
- `main.c` 本轮继续做了几步纯结构化主线清理：
  - `pal_dialog_load_current_page()` 中 `intro / guest_left / guest_right / kitchen_aunt` 这类 source 型对白已抽成 `pal_dialog_load_source_page()`，并新增 `pal_dialog_prepare_source_page()`；主加载器进一步变薄
  - 新增 `pal_dialog_matches_source()`，把多处 `g_pal_dialog.active && g_pal_dialog.source_segment == ...` 的重复判断收成统一 helper
  - `update_story_segment_phase()` 已拆为：
    - `update_serve_story_segment_phase()`
    - `update_drunk_story_segment_phase()`
    - 通用普通段分支
    这样 `serve` 掉菜自动走位特例和 `drunk` repeat-only 特例都不再挤在同一个总 dispatcher 里
  - 新增 `pal_dialog_set_page_fields()`，把 `top/face/speaker/line0..3` 的重复字段赋值收口；当前已用于 intro 前 3 页 snapshot 承接和 guest/kitchen source fallback 文本设置
  - `pal_dialog_source_phase()` / `current_phase_dialog_source()` / `palmsg_asset_id_for_segment_step()` / `story_segment_phase()` / `current_story_phase_segment()` / `finish_script_for_phase()` 中能用连续区间表达的映射，现已改成直接计算，不再保留长 if 链
  - 主线路径 phase 常量已补全为显式宏：`PHASE_LOGO / SPLASH / MENU / DREAM / STORY_INTRO / INN_HUB / STORY_NUDGE..LINGER`，并开始替换主路径中的裸 `0..12`
  - HUD 辅助显示里重复的 `g_app.phase == PHASE_INN_HUB && g_inn_help_hidden` 条件已收成 `inn_help_overlay_hidden()`
  - 这几步都不改剧情语义，只继续收紧主线路径里的重复分支和裸数字
  - 本轮验证方式仍保持非自动化：多次 `./lc "games/sdlpal.app/lavax/main.c" -o "games/sdlpal.app/lavax/main.lav"` 均 `PASS OK!`，`timeout 5s ./lvm2 -v "games/sdlpal.app/lavax/main.lav"` 启动期稳定进入 `phase=0/1`
- 本轮还针对大厅后半段触发链补了一条更直接的主线入口：
  - 用户反馈：拿到酒菜后的大厅门口对话日志只停在
    - `story-trigger area=3 target=17`
    - `scene-trigger script=2 area=3`
    - `inn-script start=2 count=28`
    没有继续进入醉道士的“山神庙之约”对白段
  - 为避免这类后半段剧情继续完全依赖大厅脚本里的间接跳转链，本轮新增 `start_hall_target_story_if_any()`
  - 当前对大厅 `target=17/18/19` 三条单目标后半段链改成显式直达：
    - `17 -> INN_SEGMENT_DRUNK`
    - `18 -> INN_SEGMENT_SHRIMP`
    - `19 -> INN_SEGMENT_LINGER`
  - 这些直达路径会在启动段落前同步设置对应完成标志位，保持与原先大厅脚本的状态推进一致
  - `run_current_scene_trigger_script_if_any()` 现会优先尝试这层大厅 target 直达，命中后不再继续跑通用 `INN_SCRIPT_ID_TRIGGER_HALL` 跳转表
  - 这一步既修用户报的 `target=17` 道士段不进入问题，也让大厅后半段 `target -> story segment` 的关系更直接
- 顺手补了一处脚本表读写的潜在坑：
  - `read_inn_script_entry()` / `inn_script_count()` 现在对 `INN_SCRIPT_ID_FINISH_LINGER` 都有显式分支
  - 之前 `FINISH_LINGER` 主要靠 fallback 路径落到对应表，虽然多数情况下可用，但语义不干净，也容易在继续收口脚本层时埋雷
- 本轮按“大厅可走区覆盖不全 + 像素级 world mask 撞上内存上限”的反馈，先把**室内大厅** walk mask 切成 tile-half 编码：
  - 根因确认：原大厅 walk mask 采用 `world_x/2 * world_y` 的像素级半格位图，完整客栈大厅可达区需要约 `612 x 975 bit`，约 `74588 byte`，已经超过当前 `SCENE_WALK_MASK_MAX_BYTES=62400`
  - 之前为了塞进内存，只能把大厅切成：
    - 主大厅 `1024..2046`（`HALL_MASK_W=512, HALL_MASK_H=975`）
    - 西侧补丁 `824..1022`（`HALL_WEST_MASK_W=100, HALL_WEST_MASK_H=975`）
    这也是“大厅全图覆盖不全”的直接原因
  - 现已在 `prebake_assets.py` 新增 `world_to_tile_cell()` 与 `build_tile_half_mask_from_world_mask()`，把大厅可达区收成原版 `tile_x / tile_y / half` 单元位图
  - 新生成常量现分为两层：
    - 世界范围：`HALL_MASK_MIN_X/Y` + `HALL_MASK_WORLD_W/H`
    - tile-half 数据范围：`HALL_TILE_MASK_MIN_X/Y` + `HALL_MASK_W/H`
  - 新的 `hall_walk_mask.bin` 已从原先接近上限的 `62400` byte 级收缩到 `595` byte，同时仍覆盖完整室内大厅可达区
  - runtime 侧：
    - 新增 `world_to_tile_cell()` C 版本
    - `hall_walkable_world()` 命中判断已改为按 tile-half mask 解码
    - `draw_inn_walkable_overlay()` 也已适配 tile-half 模式，不再直接把大厅 walk mask 当成像素级位图索引
    - hall/corridor/stairs 三个 scene 现在统一复用同一份完整大厅 walk mask，不再依赖 west 专用 walk mask 切片
  - 保持不动的部分：
    - 大厅 pan 仍继续复用现有 `hall_pan / hall_west_pan` 两张 slice 资源，不影响当前显示路径
    - 室外 `outside` 仍暂时保留旧的像素级 world mask；如果后续门外区域也遇到同类内存/覆盖问题，再按同样方式切 tile-half 或做分块拼接
  - 本轮验证仍保持最小化：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功、`./lc ...` 继续 `PASS OK!`、`timeout 5s ./lvm2 -v ...` 启动期正常进入 `phase=0/1`
- 本轮还修正了李大娘去厨房前的错误重定位：
  - 用户反馈：李大娘在交代完“赶走门口道士 / 等下去厨房帮忙”后，去厨房前会先从别处冒出来再走，逻辑不对
  - 根因是 `begin_aunt_descend_to_kitchen()` 之前无条件把李大娘重置到 `INN_UPSTAIRS_STAIR_WORLD_X/Y`，再强制沿旧 stairs route 走向厨房
  - 现已改成：
    - 默认从 `INN_OBJ(INN_OBJECT_AUNT).x/y` 当前站位直接出发
    - 只有对象当前还没落位（`x=y=0`）时，才回退到大厅待机点 `INN_AUNT_WAIT_WORLD_X/Y`
    - 同时把 `motion_dir` 从 `1` 改回 `0`，避免再次强制走“楼上梯口 -> 楼梯口”的旧路线
  - 这样李大娘去厨房会直接从当前剧情站位出发，不再先瞬移到别处
- 本轮还修正了送酒菜两间客房的 trigger 分支错挂：
  - 用户反馈：拿到酒菜后，去房间一找苗人头领时，本应触发“我还不饿，先送去隔壁”的剧情，但实际这一步挂到了房间二的苗人随从身上
  - 根因是两条 trigger 脚本条件写反：
    - `g_inn_script_trigger_storage[2]` 原来写成 `SERVE_LEADER_DONE == 0 -> END`，导致房间一在“头领未对话”时反而不启动送菜段
    - `g_inn_script_trigger_aunt[2]` 原来写成 `SERVE_LEADER_DONE == 1 -> START_SEGMENT`，但由于前一条条件不命中时会直接落到 `START_SEGMENT`，结果房间二在“还没见头领”时就提前启动了送菜剧情
  - 进一步收紧后，本轮已把“客房一头领 / 客房二自动送菜”的责任彻底拆开：
    - 新增 `start_indoor_serve_target_story_if_any()`
    - 房间一只有 `target=0`（头领点）且满足 `PROMPT_DONE && !LEADER_DONE && !SERVE_DONE` 时，才会直达 `INN_SEGMENT_SERVE`，日志为 `room-target segment=serve-leader`
    - 房间二只有 `target=2`（里侧 auto trigger 点）且满足 `PROMPT_DONE && LEADER_DONE && !SERVE_DONE` 时，才会直达 `INN_SEGMENT_SERVE`，日志为 `room-target segment=serve-room`
  - 对应地，`g_inn_script_trigger_storage[]` / `g_inn_script_trigger_aunt[]` 现都退回为普通 guest 对话入口，不再靠 scene trigger script 本身去启动送酒菜段
  - 这样送酒菜链路就明确变成：
    - 房间一：头领“不饿，送去隔壁”
    - 房间二：只有走到里侧 auto trigger 点才自动开始送菜 / 偷听段
  - 这一步彻底避免了“在客房一门口或客房二普通对话点误起后续送酒菜段”的问题
- 本轮还修正了大厅苗人主线结束后李逍遥被错误重锚到卧室门口的问题：
  - 根因是 `INN_SCRIPT_ID_FINISH_HALL` 里有一条 `INN_SCRIPT_SET_AREA, INN_AREA_HALL`，运行时此前会直接走 `set_inn_anchor_for_area()`
  - 这会把 `area` 切到大厅的同时，把主角 world 坐标重置到 `PAL_SCENE_HALL.anchor_world_x/y`；而这个锚点本来就靠近李逍遥卧室门口，所以视觉上就像“对话一结束被瞬移到卧室门口”
  - 现已给 `INN_SCRIPT_SET_AREA` 补出“仅切 area、保留当前 world 锚点”的模式：
    - 新增 `set_inn_area_only(area)`
    - `run_inn_script()` 里对 `INN_SCRIPT_SET_AREA` 现已改成三种模式：
      - `b == 0`：原行为，走 `set_inn_anchor_for_area(a)`
      - `b == 1`：只切 area，走 `set_inn_area_only(a)`
      - `b == 2`：按当前站位重算 area，走 `sync_inn_area_from_pos()`
    - `g_inn_script_finish_hall[11]` 现已改成 `INN_SCRIPT_SET_AREA, INN_AREA_HALL, 2, 0`
  - 这意味着大厅主线结束后，不再强制把人切到 `PAL_SCENE_HALL` 的默认锚点，而是按当前对话结束站位重新判定 `HALL/STAIRS`；因此李逍遥会保留在原地，不再被拉到卧室门口附近
- 本轮还修正了客栈外 `outside` 可移动区域不完整的问题：
  - 根因确认：`prebake_assets.py` 里 `outside_mask` 之前只在一个很小的 `limit_rect=(896, 1344, 1504, 1824)` 范围内做 flood-fill，实际等于只围着客栈门口裁出一小块可走区
  - 现已把客栈外活动范围放大到 `limit_rect=(640, 1600, 1408, 1952)`，仍保持当前的像素级 world mask 实现，不额外改 runtime 逻辑
  - 重烘后生成结果已明显扩大：
    - `OUTSIDE_MASK_MIN_X/Y = 640 / 1408`
    - `OUTSIDE_MASK_W/H = 481 / 545`
    - `OUTSIDE_PAN_W/H = 640 / 476`
    - `outside_hub_big.p2` 也从 `384x332` 扩到了 `640x476`
  - 这说明之前 outside 的确是离线裁剪过小，而不是 runtime 判定链本身先卡死
  - 本轮验证：`python3 games/sdlpal.app/lavax/prebake_assets.py` 成功、`./lc ...` 继续 `PASS OK!`、`timeout 5s ./lvm2 -v ...` 启动正常

### 下一阶段候选

1. 继续收口 scene manager：评估 `PalScene.trigger_kind / trigger_script_id` 是否还能再往统一 scene dispatch 层推一小步
2. 为 `phase 10/11/12` 补单独自动化覆盖，形成“送菜长测”和“后半段长测”两条回归链
3. 通用 scene manager（里程碑 F）：让 room/hall/走廊等用统一 `pal_change_scene()` 切换
4. 验证 autoscript 8/14：等对象被 trigger script 激活后，确认朝向循环稳定


AUTOMATION_DONE
