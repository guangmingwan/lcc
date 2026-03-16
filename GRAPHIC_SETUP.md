# LavaX 图形界面配置说明

## 方案 1：使用 VNC 远程桌面

### 1. 配置文件说明

项目已配置以下文件：
- `.ide/Dockerfile` - Docker 镜像构建文件，包含 VNC/XRDP 图形环境
- `.cnb.yml` - CNB.cool 平台资源配置

### 2. 使用步骤

#### 构建自定义镜像
```bash
# 在 CNB.cool 平台启动时，会自动使用 .ide/Dockerfile 构建镜像
# 或者手动构建
docker build -t lavax-gui-env:latest -f .ide/Dockerfile .
```

#### 启动云开发环境
1. 在 CNB.cool 平台启动项目
2. 系统会根据 `.cnb.yml` 分配资源（4 CPU, 8Gi 内存）

#### 启动 VNC 服务
```bash
# 在 WebIDE 终端中执行
vncserver :1 -geometry 1280x800 -depth 24
```

#### 连接图形界面
1. 获取环境的公网 IP/域名 + VNC 端口（通常是 5901）
2. 本地使用 VNC Viewer 连接：
   - 服务器：`公网IP:5901` 或 `域名:5901`
   - 密码：`123456`

#### 运行 LavaX 图形程序
```bash
# 在 VNC 图形界面中打开终端
cd /workspace
./lvm -g test/test_block.lav
```

## 方案 2：使用 XRDP 远程桌面

### 启动 XRDP 服务
```bash
# 在 WebIDE 终端中执行
service xrdp start
service xrdp-sesman start
```

### 连接 XRDP
1. 获取环境的公网 IP/域名 + RDP 端口（3389）
2. 本地使用 Windows 远程桌面连接：
   - 服务器：`公网IP:3389` 或 `域名:3389`
   - 用户名：`root`
   - 密码：`cnb123`（需要在 Dockerfile 中设置）

## 注意事项

1. **端口映射**：确保 CNB.cool 平台已映射 5901（VNC）和 3389（RDP）端口
2. **安全设置**：生产环境建议修改默认密码
3. **网络访问**：确保本地网络可以访问到云环境的公网 IP
4. **资源要求**：图形程序需要足够的 CPU 和内存资源

## 本地 VNC Viewer 下载

- Windows: https://www.realvnc.com/en/connect/download/viewer/
- Linux: `sudo apt-get install remmina`
- macOS: 可使用内置的屏幕共享或下载 RealVNC Viewer
