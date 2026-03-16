FROM cnbcool/default-dev-env:latest

# 安装 SSH 服务器
RUN apt-get update && apt-get install -y openssh-server

# 配置 SSH 允许密码登录
RUN sed -i 's/#PasswordAuthentication yes/PasswordAuthentication yes/' /etc/ssh/sshd_config

# 设置 root 密码
RUN echo "root:cnb123" | chpasswd

# 创建 SSH 运行目录
RUN mkdir -p /var/run/sshd

# 暴露 SSH 端口
EXPOSE 22

# 启动 SSH 服务
CMD ["/usr/sbin/sshd", "-D"]
