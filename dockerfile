
FROM debian:trixie

# 必要なパッケージを一括インストール
RUN apt update && \
    apt install -y \
      gcc make git binutils libc6-dev vim just \
    && apt clean && rm -rf /var/lib/apt/lists/*

# 作業ディレクトリ
WORKDIR /work
ADD .gitconfig /root/
