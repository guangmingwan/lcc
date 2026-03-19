FROM cnbcool/default-dev-env:latest

# 配置腾讯云 APT 源（兼容新旧 Debian 版本）
RUN if [ -f /etc/apt/sources.list.d/debian.sources ]; then \
        cp /etc/apt/sources.list.d/debian.sources /etc/apt/sources.list.d/debian.sources.bak && \
        sed -i 's|http://deb.debian.org|http://mirrors.cloud.tencent.com|g' /etc/apt/sources.list.d/debian.sources; \
    elif [ -f /etc/apt/sources.list ]; then \
        cp /etc/apt/sources.list /etc/apt/sources.list.bak && \
        sed -i 's|http://deb.debian.org|http://mirrors.cloud.tencent.com|g' /etc/apt/sources.list && \
        sed -i 's|http://security.debian.org|http://mirrors.cloud.tencent.com|g' /etc/apt/sources.list; \
    fi && \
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

# 配置输入法环境变量
ENV GTK_IM_MODULE=fcitx \
    QT_IM_MODULE=fcitx \
    XMODIFIERS=@im=fcitx

# 安装 Chromium 浏览器
RUN apt-get install -y chromium

# 安装 noVNC (浏览器访问)
RUN apt-get install -y novnc websockify

# 安装编译工具（LavaX 开发必备）
RUN apt-get install -y build-essential

# 安装 SDL1 开发库（LavaX 图形支持需要）
RUN apt-get install -y libsdl1.2-dev

# 安装 SDL2 开发库
RUN apt-get install -y libsdl2-dev

# 配置 VNC 启动文件 (LXQT 桌面)
RUN mkdir -p /root/.vnc && \
    echo '#!/bin/sh' > /root/.vnc/xstartup && \
    echo '' >> /root/.vnc/xstartup && \
    echo '# Start D-Bus session' >> /root/.vnc/xstartup && \
    echo 'if [ -z "$DBUS_SESSION_BUS_ADDRESS" ]; then' >> /root/.vnc/xstartup && \
    echo '    eval $(dbus-launch --sh-syntax --exit-with-session)' >> /root/.vnc/xstartup && \
    echo 'fi' >> /root/.vnc/xstartup && \
    echo '' >> /root/.vnc/xstartup && \
    echo 'xrdb "$HOME/.Xresources"' >> /root/.vnc/xstartup && \
    echo 'xsetroot -solid grey' >> /root/.vnc/xstartup && \
    echo '' >> /root/.vnc/xstartup && \
    echo '# Start LXQT desktop' >> /root/.vnc/xstartup && \
    echo 'export XKL_XMODMAP_DISABLE=1' >> /root/.vnc/xstartup && \
    echo 'unset SESSION_MANAGER' >> /root/.vnc/xstartup && \
    echo '' >> /root/.vnc/xstartup && \
    echo '/usr/bin/startlxqt &' >> /root/.vnc/xstartup && \
    chmod +x /root/.vnc/xstartup

# 配置 VNC 密码
RUN echo "123456" | vncpasswd -f > /root/.vnc/passwd && \
    chmod 600 /root/.vnc/passwd

# 配置 XRDP
RUN if [ ! -f /etc/X11/Xwrapper.config ]; then \
        mkdir -p /etc/X11 && \
        echo "allowed_users=anybody" > /etc/X11/Xwrapper.config; \
    else \
        sed -i 's/allowed_users=console/allowed_users=anybody/' /etc/X11/Xwrapper.config || \
        echo "allowed_users=anybody" >> /etc/X11/Xwrapper.config; \
    fi

# 暴露 VNC、XRDP 和 noVNC 端口
EXPOSE 5901 3389 6080

# 启动脚本：同时启动 VNC 和 noVNC（以后台方式运行）
RUN cat > /root/start-services.sh << 'EOF'
#!/bin/sh
export USER=$(whoami)

# 清理旧的 VNC 锁文件
rm -f /tmp/.X1-lock /tmp/.X11-unix/X1

# 启动 VNC 服务器
vncserver :1 -geometry 1280x800 -depth 24

# 等待 VNC 启动
sleep 2

# 启动 websockify（noVNC 桥接）
websockify --web=/usr/share/novnc 6080 localhost:5901 &

# 保持容器运行
tail -f /dev/null
EOF
RUN chmod +x /root/start-services.sh

CMD ["/root/start-services.sh"]
