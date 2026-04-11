#!/usr/bin/env node
/**
 * npm build script for @netwan/lava
 * 复制编译好的二进制文件到对应平台目录
 */

const fs = require('fs');
const path = require('path');
const { execSync } = require('child_process');

// 获取平台和架构
const platform = process.platform; // 'linux', 'darwin', 'win32'
const arch = process.arch;        // 'x64', 'arm64'

console.log('========================================');
console.log('  LavaX NPM Build Script');
console.log('========================================');
console.log(`Platform: ${platform}`);
console.log(`Architecture: ${arch}`);
console.log('');

// 确定平台目录名称
let platformDir;
switch (platform) {
  case 'linux':
    platformDir = arch === 'arm64' ? 'linux-arm64' : 'linux-x64';
    break;
  case 'darwin':
    platformDir = `darwin-${arch}`;
    break;
  case 'win32':
    platformDir = 'win-x64';
    break;
  default:
    console.warn(`Unknown platform: ${platform}, using linux-x64 as default`);
    platformDir = 'linux-x64';
}

// 确定可执行文件扩展名
const exeExt = platform === 'win32' ? '.exe' : '';

console.log(`Target directory: binaries/${platformDir}`);
console.log(`Executable extension: ${exeExt || '(none)'}`);
console.log('');

// 获取脚本所在目录
const scriptDir = __dirname;

// 源文件目录（npm 目录的上级目录）
const sourceDir = path.join(scriptDir, '..');

// 目标目录
const targetDir = path.join(scriptDir, 'binaries', platformDir);

// 确保目标目录存在
if (!fs.existsSync(targetDir)) {
  fs.mkdirSync(targetDir, { recursive: true });
  console.log(`Created directory: ${targetDir}`);
}

// 要复制的二进制文件列表
const binaries = ['lc', 'lpp', 'lvm1', 'lvm2'];

console.log('Copying binaries:');
console.log('------------------');

let copiedCount = 0;
let missingCount = 0;

for (const bin of binaries) {
  const sourceFile = path.join(sourceDir, `${bin}${exeExt}`);
  const targetFile = path.join(targetDir, `${bin}${exeExt}`);

  if (fs.existsSync(sourceFile)) {
    // 复制文件
    fs.copyFileSync(sourceFile, targetFile);
    // 设置可执行权限（非 Windows）
    if (platform !== 'win32') {
      fs.chmodSync(targetFile, '755');
    }
    const stats = fs.statSync(targetFile);
    const sizeKB = (stats.size / 1024).toFixed(2);
    console.log(`  ✓ ${bin}${exeExt} -> ${sizeKB} KB`);
    copiedCount++;
  } else {
    console.log(`  ✗ ${bin}${exeExt} not found in ${sourceDir}`);
    missingCount++;
  }
}

// Windows 平台额外复制 SDL DLL
if (platform === 'win32') {
  console.log('');
  console.log('Copying SDL DLLs:');
  const dlls = ['SDL.dll', 'SDL2.dll'];
  for (const dll of dlls) {
    const sourceDll = path.join(sourceDir, dll);
    const targetDll = path.join(targetDir, dll);
    if (fs.existsSync(sourceDll)) {
      fs.copyFileSync(sourceDll, targetDll);
      const stats = fs.statSync(targetDll);
      const sizeKB = (stats.size / 1024).toFixed(2);
      console.log(`  ✓ ${dll} -> ${sizeKB} KB`);
    }
  }
}

console.log('');
console.log('========================================');

if (copiedCount === binaries.length && missingCount === 0) {
  console.log('  Build complete!');
  console.log(`  All ${copiedCount} files copied to ${platformDir}`);
} else if (missingCount > 0) {
  console.log(`  Warning: ${missingCount} file(s) missing`);
  console.log(`  Copied ${copiedCount}/${binaries.length} files`);
  console.log('');
  console.log('Please run the following in the root directory first:');
  console.log('  make all');
} else {
  console.log(`  Copied ${copiedCount}/${binaries.length} files`);
}

console.log('========================================');
console.log('');

// ============================================================
// 检查 binaries 目录的二进制文件
// ============================================================
console.log('Checking binaries:');
console.log('------------------');

const binariesDir = path.join(scriptDir, 'binaries');
let checkErrors = 0;

// Windows 文件系统不支持 Unix 权限位，只能在实际 Linux 系统上设置
const canChmod = platform !== 'win32';

if (fs.existsSync(binariesDir)) {
  // 获取所有平台目录
  const platforms = fs.readdirSync(binariesDir).filter(name => {
    return fs.statSync(path.join(binariesDir, name)).isDirectory();
  });

  for (const plat of platforms) {
    const platDir = path.join(binariesDir, plat);
    const isWindows = plat.startsWith('win-');
    const platExeExt = isWindows ? '.exe' : '';

    console.log(`\n[${plat}]`);

    for (const bin of binaries) {
      const binFile = path.join(platDir, `${bin}${platExeExt}`);

      if (!fs.existsSync(binFile)) {
        console.log(`  ✗ ${bin}${platExeExt} - 文件缺失`);
        checkErrors++;
        continue;
      }

      // 非 Windows 平台检查执行权限（仅在 Linux/macOS 系统上有效）
      if (!isWindows && canChmod) {
        try {
          const stats = fs.statSync(binFile);
          const mode = stats.mode;
          // 检查是否有执行权限 (任意用户)
          const hasExecPerm = (mode & 0o111) !== 0;

          if (!hasExecPerm) {
            console.log(`  ! ${bin}${platExeExt} - 无执行权限，正在修正...`);
            fs.chmodSync(binFile, '755');
            console.log(`  ✓ ${bin}${platExeExt} - 权限已修正为 755`);
          } else {
            console.log(`  ✓ ${bin}${platExeExt} - 正常`);
          }
        } catch (err) {
          console.log(`  ✗ ${bin}${platExeExt} - 检查权限失败: ${err.message}`);
          checkErrors++;
        }
      } else {
        // Windows 上跳过权限检查
        console.log(`  ✓ ${bin}${platExeExt} - 正常`);
      }
    }

    // Windows 平台检查 SDL DLL
    if (isWindows) {
      const dlls = ['SDL.dll', 'SDL2.dll'];
      for (const dll of dlls) {
        const dllFile = path.join(platDir, dll);
        if (!fs.existsSync(dllFile)) {
          console.log(`  ✗ ${dll} - 文件缺失`);
          checkErrors++;
        } else {
          console.log(`  ✓ ${dll} - 正常`);
        }
      }
    }
  }
} else {
  console.log('  binaries 目录不存在');
}

console.log('');
console.log('========================================');

if (checkErrors > 0) {
  console.log(`  检查完成，发现 ${checkErrors} 个问题`);
} else {
  console.log('  所有二进制文件检查通过');
}

console.log('========================================');
console.log('');

// ============================================================
// 复制 games 目录
// ============================================================
console.log('Copying games directory:');
console.log('------------------');

const sourceGamesDir = path.join(scriptDir, '..', 'games');
const targetGamesDir = path.join(scriptDir, 'games');

function copyDirSync(src, dest) {
  if (!fs.existsSync(src)) {
    console.log(`  ✗ Source directory not found: ${src}`);
    return false;
  }

  // 创建目标目录
  if (!fs.existsSync(dest)) {
    fs.mkdirSync(dest, { recursive: true });
  }

  // 读取源目录内容
  const entries = fs.readdirSync(src, { withFileTypes: true });
  let copiedFiles = 0;
  let copiedDirs = 0;

  for (const entry of entries) {
    const srcPath = path.join(src, entry.name);
    const destPath = path.join(dest, entry.name);

    if (entry.isDirectory()) {
      // 递归复制子目录
      const subdirFiles = copyDirSync(srcPath, destPath);
      copiedFiles += subdirFiles;
      copiedDirs++;
    } else {
      // 复制文件
      fs.copyFileSync(srcPath, destPath);
      copiedFiles++;
    }
  }

  if (copiedDirs > 0) {
    console.log(`  ✓ Copied ${copiedDirs} directories, ${copiedFiles} files to games/`);
  } else {
    console.log(`  ✓ Copied ${copiedFiles} files to games/`);
  }
  return copiedFiles;
}

let gamesCopied = false;
if (fs.existsSync(sourceGamesDir)) {
  copyDirSync(sourceGamesDir, targetGamesDir);
  gamesCopied = true;
} else {
  console.log('  Warning: games directory not found in source');
}

console.log('');
console.log('========================================');
console.log('  All tasks completed!');
console.log('========================================');
console.log('');

// 如果有缺失文件或检查错误，退出码为 1
if (missingCount > 0 || checkErrors > 0) {
  process.exit(1);
}
