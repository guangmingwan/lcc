#!/usr/bin/env node
const { execFileSync } = require('child_process');
const path = require('path');
const fs = require('fs');

function getBinaryName(baseName) {
  const platform = process.platform === 'win32' ? 'win' : process.platform;
  const arch = process.arch;
  const platformDir = `${platform}-${arch}`;
  const binaryName = process.platform === 'win32' ? `${baseName}.exe` : baseName;
  return path.join('..', 'binaries', platformDir, binaryName);
}

const binPath = path.join(__dirname, getBinaryName('lvm2'));

// 处理参数：如果参数是 games/ 开头，检查是否存在，不存在则从 lava 安装目录查找
const args = process.argv.slice(2);
if (args.length > 0) {
  const firstArg = args[0];
  // 检查是否是 games/ 开头的路径
  if (firstArg.startsWith('games/') || firstArg.startsWith('games\\')) {
    // 先检查当前工作目录
    console.log(`Checking for game file at: ${firstArg}`);
    const localPath = path.resolve(firstArg);
    if (!fs.existsSync(localPath)) {
      // 从 lava 安装目录查找
      const lavaGamesPath = path.join(__dirname, '..', firstArg);
      console.log(`Checking for game file at: ${lavaGamesPath}`);
      if (fs.existsSync(lavaGamesPath)) {
        args[0] = lavaGamesPath;
      }
    } else {
      args[0] = localPath;
    }
  }
}
console.log(`Executing binary: ${binPath} with args: ${args.join(' ')}`);
try {
  execFileSync(binPath, args, { stdio: 'inherit' });
} catch (e) {
  process.exit(e.status || 1);
}
