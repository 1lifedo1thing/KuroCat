#!/usr/bin/env bash
# KuroCat 免密码安装：只安装给当前用户（~/.local），不需要 sudo / 开机密码。
# 适用于 统信 UOS、银河麒麟 Kylin、深度 Deepin、Ubuntu、Debian 等。
# 用法：在解压后的文件夹里右键「在终端中打开」，执行：bash install.sh
set -euo pipefail

# Messages follow the terminal locale: zh_* (or unset) → 中文, ru_* → Русский, anything else → English.
case "${LC_ALL:-${LC_MESSAGES:-${LANG:-}}}" in
    ru*) KC_LANG=ru ;;
    zh*|""|C|POSIX) KC_LANG=zh ;;
    *) KC_LANG=en ;;
esac
msg() { case "$KC_LANG" in en) printf '%s\n' "$2" ;; ru) printf '%s\n' "$3" ;; *) printf '%s\n' "$1" ;; esac; }

HERE="$(cd "$(dirname "$0")" && pwd)"
DATA_HOME="${XDG_DATA_HOME:-$HOME/.local/share}"
BIN_DIR="$HOME/.local/bin"
APP_DIR="$DATA_HOME/applications"
ICON_DIR="$DATA_HOME/icons/hicolor/scalable/apps"

if [ ! -f "$HERE/kurocat" ]; then
    msg "找不到 kurocat 程序文件，请在解压后的 KuroCat 文件夹里运行本脚本。" \
        "Can't find the kurocat program file. Run this script inside the extracted KuroCat folder." \
        "Не найден файл программы kurocat. Запустите скрипт в распакованной папке KuroCat." >&2
    exit 1
fi

# 先确认这台电脑能运行（CPU 架构 / 系统 glibc 版本），避免装完了才发现打不开
if ! VERSION_OUT="$("$HERE/kurocat" --version 2>&1)"; then
    msg "这台电脑无法运行当前的 KuroCat 安装包：" \
        "This computer can't run this KuroCat package:" \
        "Этот компьютер не может запустить этот пакет KuroCat:" >&2
    echo "  $VERSION_OUT" >&2
    echo "" >&2
    msg "常见原因：" "Common causes:" "Частые причины:" >&2
    msg "  1. CPU 架构不匹配：当前电脑是 $(uname -m)。x86_64/兆芯/海光 请下载 x86_64 包，" \
        "  1. Wrong CPU architecture: this computer is $(uname -m). x86_64 / Zhaoxin / Hygon need the x86_64 package," \
        "  1. Не та архитектура процессора: у этого компьютера $(uname -m). Для x86_64 / Zhaoxin / Hygon нужен пакет x86_64," >&2
    msg "     飞腾/鲲鹏/麒麟 ARM 电脑 请下载 arm64 包；龙芯（loongarch64/mips64）暂不支持。" \
        "     Phytium / Kunpeng / Kylin ARM PCs need the arm64 package; Loongson (loongarch64/mips64) isn't supported yet." \
        "     для Phytium / Kunpeng / Kylin ARM — пакет arm64; Loongson (loongarch64/mips64) пока не поддерживается." >&2
    msg "  2. 缺少图形库：请在应用商店或终端安装 libgtk-3-0 和 libxi6。" \
        "  2. Missing graphics libraries: install libgtk-3-0 and libxi6 from your app store or terminal." \
        "  2. Нет графических библиотек: установите libgtk-3-0 и libxi6 из магазина приложений или в терминале." >&2
    exit 1
fi

mkdir -p "$BIN_DIR" "$APP_DIR" "$ICON_DIR"

# 先关掉正在运行的旧版小猫（新版本启动时也会自动接管，这里只是更干净）
pkill -x kurocat >/dev/null 2>&1 || true

install -m 755 "$HERE/kurocat" "$BIN_DIR/kurocat.new"
mv -f "$BIN_DIR/kurocat.new" "$BIN_DIR/kurocat"
[ -f "$HERE/kurocat.svg" ] && install -m 644 "$HERE/kurocat.svg" "$ICON_DIR/kurocat.svg"

# 写入「开始菜单 / 启动器」图标（同名文件会覆盖系统里旧的 .deb 版本入口）
if [ -f "$HERE/kurocat.desktop" ]; then
    sed "s|^Exec=.*|Exec=\"$BIN_DIR/kurocat\"|" "$HERE/kurocat.desktop" > "$APP_DIR/kurocat.desktop"
else
    cat > "$APP_DIR/kurocat.desktop" <<EOF
[Desktop Entry]
Name=KuroCat
Name[zh_CN]=KuroCat 黑猫键盘桌宠
Name[ru]=KuroCat — питомец-котик
Exec="$BIN_DIR/kurocat"
Icon=kurocat
Terminal=false
Type=Application
Categories=Utility;Amusement;
EOF
fi
chmod 644 "$APP_DIR/kurocat.desktop"
command -v update-desktop-database >/dev/null 2>&1 && update-desktop-database "$APP_DIR" >/dev/null 2>&1 || true
command -v gtk-update-icon-cache >/dev/null 2>&1 && gtk-update-icon-cache -q "$DATA_HOME/icons/hicolor" >/dev/null 2>&1 || true

msg "KuroCat 已安装到 $BIN_DIR/kurocat（$VERSION_OUT），无需管理员密码。" \
    "KuroCat is installed to $BIN_DIR/kurocat ($VERSION_OUT). No admin password needed." \
    "KuroCat установлен в $BIN_DIR/kurocat ($VERSION_OUT). Пароль администратора не нужен."
msg "以后可以在「启动器 / 开始菜单」里搜索 KuroCat 打开；卸载请运行 bash uninstall.sh" \
    "Find KuroCat in your launcher / start menu later. To uninstall, run bash uninstall.sh" \
    "Потом KuroCat можно найти в меню приложений. Для удаления запустите bash uninstall.sh"

# 立即启动
nohup "$BIN_DIR/kurocat" >/dev/null 2>&1 &
