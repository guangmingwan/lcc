#!/usr/bin/env node
const { execFileSync } = require('child_process');
const path = require('path');

function getBinaryName(baseName) {
  const platform = process.platform;
  const arch = process.arch;
  
  if (platform === 'win32') {
    return `${baseName}.exe`;
  }
  
  const platformDir = `${platform}-${arch}`;
  return path.join('..', 'binaries', platformDir, baseName);
}

const binPath = path.join(__dirname, getBinaryName('lvm2'));
try {
  execFileSync(binPath, process.argv.slice(2), { stdio: 'inherit' });
} catch (e) {
  process.exit(e.status || 1);
}
