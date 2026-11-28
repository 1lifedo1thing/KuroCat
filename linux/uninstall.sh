#!/usr/bin/env bash
# 卸载通过 install.sh 免密码安装的 KuroCat（只删除当前用户目录下的文件）。
# 如果你是用 .deb 安装的，请改用：sudo apt remove kurocat
set -uo pipefail

# Messages follow the terminal locale: zh_* (or unset) → 中文, ru_* → Русский, anything else → English.
case "${LC_ALL:-${LC_MESSAGES:-${LANG:-}}}" in
    ru*) KC_LANG=ru ;;
    zh*|""|C|POSIX) KC_LANG=zh ;;
    *) KC_LANG=en ;;
esac
msg() { case "$KC_LANG" in en) printf '%s\n' "$2" ;; ru) printf '%s\n' "$3" ;; *) printf '%s\n' "$1" ;; esac; }

DATA_HOME="${XDG_DATA_HOME:-$HOME/.local/share}"
CONFIG_HOME="${XDG_CONFIG_HOME:-$HOME/.config}"

pkill -x kurocat >/dev/null 2>&1 || true
rm -f "$HOME/.local/bin/kurocat" \
      "$DATA_HOME/applications/kurocat.desktop" \
      "$DATA_HOME/icons/hicolor/scalable/apps/kurocat.svg" \
      "$CONFIG_HOME/autostart/kurocat.desktop"
command -v update-desktop-database >/dev/null 2>&1 && update-desktop-database "$DATA_HOME/applications" >/dev/null 2>&1 || true

msg "KuroCat 已卸载。（设置文件保留在 $CONFIG_HOME/kurocat，如不需要可手动删除）" \
    "KuroCat is uninstalled. (Settings are kept in $CONFIG_HOME/kurocat; delete that folder if you don't need them.)" \
    "KuroCat удалён. (Настройки остались в $CONFIG_HOME/kurocat — удалите эту папку, если они не нужны.)"
