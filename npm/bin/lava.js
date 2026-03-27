#!/usr/bin/env node
const path = require('path');
const fs = require('fs');

// 读取 package.json 获取版本信息
const packageJsonPath = path.join(__dirname, '..', 'package.json');
const pkg = JSON.parse(fs.readFileSync(packageJsonPath, 'utf8'));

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
console.log('');
console.log('更多信息请查看：https://github.com/netwan/Lc-linux');
console.log('');
