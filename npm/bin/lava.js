#!/usr/bin/env node
const path = require('path');
const fs = require('fs');

// 读取 package.json 获取版本信息
const packageJsonPath = path.join(__dirname, '..', 'package.json');
const pkg = JSON.parse(fs.readFileSync(packageJsonPath, 'utf8'));

// 检查是否有 --games 或 -g 参数
const showGames = process.argv.includes('--games') || process.argv.includes('-g');

if (showGames) {
  // 显示游戏列表和运行方法
  console.log(`@netwan/lava v${pkg.version}`);
  console.log('');
  console.log('LavaX 示例游戏和演示程序');
  console.log('========================');
  console.log('');

  // 获取 games 目录路径
  const gamesDir = path.join(__dirname, '..', 'games');

  if (fs.existsSync(gamesDir)) {
    const items = fs.readdirSync(gamesDir, { withFileTypes: true });

    // 列出 .c 源文件
    const cFiles = items.filter(item => item.isFile() && item.name.endsWith('.c'));
    if (cFiles.length > 0) {
      console.log('📝 演示源代码 (.c 文件)：');
      console.log('');
      for (const file of cFiles) {
        console.log(`  ${file.name}`);
      }
      console.log('');
    }

    // 动态扫描所有 .app 目录和 .lav 文件
    const appDirs = items.filter(item => item.isDirectory() && item.name.endsWith('.app'));
    const lavFiles = items.filter(item => item.isFile() && item.name.endsWith('.lav'));

    if (appDirs.length > 0 || lavFiles.length > 0) {
      console.log('🎮 可用游戏和程序：');
      console.log('');
      
      // 列出 .app 目录
      for (const dir of appDirs) {
        const gameName = dir.name.replace('.app', '');
        console.log(`  lvm2 games/${dir.name}          # 运行${gameName}`);
      }
      
      // 列出独立的 .lav 文件
      for (const file of lavFiles) {
        const fileName = file.name.replace('.lav', '');
        console.log(`  lvm2 games/${file.name}          # 运行${fileName}`);
      }
      console.log('');
    } else {
      console.log('⚠ 未找到任何游戏程序');
      console.log('');
    }

    console.log('键盘映射：');
    console.log('  方向键: ↑↓←→  |  A: L/Space  |  B: K/Ctrl');
    console.log('  X: P/Shift    |  Y: O/Alt     |  退出: ESC');
    console.log('');
  } else {
    console.log('⚠ 未找到 games 目录');
    console.log('');
    console.log('游戏文件未安装到此 npm 包中。');
    console.log('');
  }
} else {
  // 显示默认帮助信息
  console.log(`@netwan/lava v${pkg.version}`);
  console.log('');
  console.log('LavaX 编译器与虚拟机工具集');
  console.log('========================');
  console.log('');
  console.log('本软件包包含以下工具：');
  console.log('');
  console.log('  lc      - LavaX C 语言编译器，将 C 源码编译为 .lav 字节码');
  console.log('  lpp     - LPP 预处理器（基于 TinyCC 移植），替代 GNU cpp');
  console.log('  lvm1    - SDL1 版虚拟机，支持控制台 stdout/stdin');
  console.log('  lvm2    - SDL2 版虚拟机，纯 GUI 模式');
  console.log('');
  console.log('使用方法：');
  console.log('  编译源码：lc source.c -o output.lav');
  console.log('  运行程序：lvm2 program.lav');
  console.log('  查看游戏：lava --games 或 lava -g');
  console.log('');
  console.log('更多信息请查看：https://github.com/netwan/Lc-linux');
  console.log('');
}
