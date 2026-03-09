FROM cnbcool/default-dev-env:latest

# 配置腾讯云 APT 源
RUN cp /etc/apt/sources.list.d/debian.sources /etc/apt/sources.list.d/debian.sources.bak && \
    sed -i 's|http://deb.debian.org/debian|http://mirrors.cloud.tencent.com/debian/|g' /etc/apt/sources.list.d/debian.sources && \
    sed -i 's|http://deb.debian.org/debian-security|http://mirrors.cloud.tencent.com/debian-security/|g' /etc/apt/sources.list.d/debian.sources && \
    apt-get update

# 安装 VNC 服务器
RUN apt-get install -y tightvncserver dbus-x11 x11-utils

# 安装 LXQT 桌面环境
RUN apt-get install -y \
    lxqt-core lxqt-config lxqt-about lxqt-runner \
    lxqt-sudo lxqt-admin pcmanfm-qt \
    lxqt-openssh-askpass lxqt-policykit

# 安装中文字体和输入法
RUN apt-get install -y fonts-wqy-microhei fonts-wqy-zenhei fcitx fcitx-pinyin

# 安装 Chromium 浏览器
RUN apt-get install -y chromium

# 安装 noVNC (浏览器访问)
RUN apt-get install -y novnc websockify

# 安装 SDL1 开发库（LavaX 需要）
RUN apt-get install -y libsdl1.2-dev

# 配置 VNC 启动文件 (LXQT 桌面)
RUN mkdir -p /root/.vnc && \
    cat > /root/.vnc/xstartup << 'EOF'
#!/bin/sh

# Start D-Bus session
if [ -z "$DBUS_SESSION_BUS_ADDRESS" ]; then
    eval $(dbus-launch --sh-syntax --exit-with-session)
fi

xrdb "$HOME/.Xresources"
xsetroot -solid grey

# Start LXQT desktop
export XKL_XMODMAP_DISABLE=1
unset SESSION_MANAGER

/usr/bin/startlxqt &
EOF
    && chmod +x /root/.vnc/xstartup

# 配置 VNC 密码（示例：123456）
RUN echo "123456" | vncpasswd -f > /root/.vnc/passwd && \
    chmod 600 /root/.vnc/passwd

# 配置 XRDP
RUN sed -i 's/allowed_users=console/allowed_users=anybody/' /etc/X11/Xwrapper.config

# 暴露 VNC、XRDP 和 noVNC 端口
EXPOSE 5901 3389 6080

# 启动脚本：同时启动 VNC 和 noVNC
RUN echo '#!/bin/sh\n\
export USER=$(whoami)\n\
vncserver :1 -geometry 1280x800 -depth 24\n\
sleep 2\n\
websockify --web=/usr/share/novnc 6080 localhost:5901\n\
' > /root/start-services.sh && chmod +x /root/start-services.sh

CMD ["/root/start-services.sh"]
