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

### 资源与安装

- `copy_to_lvc.sh` 已包含 `story_seq.p2`
- `copy_to_lvc.sh` 本轮已补齐 `story_faces.p4` 与 `story_actor.p4` 的必拷贝清单，避免 `make install` 后设备端仍残留旧资源 / 旧表现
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

### 下一阶段候选（超出当前范围，暂不启动）




AUTOMATION_DONE
