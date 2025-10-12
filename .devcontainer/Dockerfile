FROM ghcr.io/breadfish64/clang-p2996:latest

ARG REMOTE_USER
ARG REMOTE_UID
ARG REMOTE_GID

LABEL org.opencontainers.image.title="AdventOfCode"
LABEL org.opencontainers.image.vendor="BreadFish64"

SHELL ["/bin/bash", "-c"]

RUN <<EOF
set -e

apt-get update
apt-get install -y adduser software-properties-common 7zip zstd curl git python3 python-is-python3 cmake ninja-build z3 gdb 

add-apt-repository ppa:fish-shell/release-4
apt-get update
apt-get install -y fish

EOF

RUN <<EOF

userdel -r ubuntu
addgroup --gid $REMOTE_GID $REMOTE_USER
adduser --disabled-password --uid $REMOTE_UID --gid $REMOTE_GID $REMOTE_USER --shell /usr/bin/fish

EOF

USER $REMOTE_USER
ENV HOME=/home/$REMOTE_USER
SHELL ["/usr/bin/fish", "-c"]

RUN <<EOF

set -U fish_greeting ""

curl -sL https://raw.githubusercontent.com/jorgebucaran/fisher/main/functions/fisher.fish | source
fisher install jorgebucaran/fisher
fisher install IlanCosman/tide@v6
tide configure --auto --style=Rainbow --prompt_colors='True color' --show_time='12-hour format' --rainbow_prompt_separators=Angled --powerline_prompt_heads=Sharp --powerline_prompt_tails=Round --powerline_prompt_style='Two lines, character' --prompt_connection=Disconnected --powerline_right_prompt_frame=No --prompt_spacing=Compact --icons='Many icons' --transient=No

EOF