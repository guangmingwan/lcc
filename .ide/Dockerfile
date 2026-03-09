FROM cnbcool/default-dev-env:latest

# 安装桌面环境、VNC、XRDP
RUN apt-get update && apt-get install -y \
    xfce4 xfce4-goodies tightvncserver xrdp \
    chromium

# 安装 SDL2 开发库（LavaX 需要）
RUN apt-get install -y libsdl2-dev

# 配置 VNC 密码（示例：123456）
RUN mkdir -p /root/.vnc && \
    echo "123456" | vncpasswd -f > /root/.vnc/passwd && \
    chmod 600 /root/.vnc/passwd

# 配置 XRDP
RUN sed -i 's/allowed_users=console/allowed_users=anybody/' /etc/X11/Xwrapper.config

# 暴露 VNC 和 XRDP 端口
EXPOSE 5901 3389

# 启动 VNC 服务
CMD ["vncserver", ":1", "-geometry", "1280x800", "-depth", "24"]
