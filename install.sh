#!/bin/sh
# Link this keyboard and the wireless driver into an upstream QMK checkout.
#   ./install.sh [--hid-battery] [path/to/qmk_firmware]
#     default path: `qmk config user.qmk_home`, else ~/qmk_firmware
#     --hid-battery: also apply patches/qmk-hid-battery.patch to QMK core (native USB battery)
# Then: qmk compile -kb rk/r65_trimode -km default
set -eu

here=$(cd "$(dirname "$0")" && pwd)
hid_battery=no
if [ "${1:-}" = "--hid-battery" ]; then hid_battery=yes; shift; fi
qmk_home=${1:-$(qmk config -ro user.qmk_home 2>/dev/null | sed -n 's|^user\.qmk_home=\(/[^ ]*\).*|\1|p')}
qmk_home=${qmk_home:-$HOME/qmk_firmware}

if [ ! -f "$qmk_home/quantum/quantum.h" ]; then
    echo "QMK checkout not found at '$qmk_home' (pass its path as argument)." >&2
    exit 1
fi

link() {
    src=$here/$1 dst=$qmk_home/$1
    mkdir -p "$(dirname "$dst")"
    if [ -e "$dst" ] && [ ! -L "$dst" ]; then
        echo "$dst exists and is not a symlink, leaving it alone." >&2
        exit 1
    fi
    ln -sfn "$src" "$dst"
    echo "linked $dst -> $src"
}

link keyboards/rk/r65_trimode
link keyboards/linker/wireless

if [ "$hid_battery" = yes ]; then
    patch=$here/patches/qmk-hid-battery.patch
    if git -C "$qmk_home" apply --check -R "$patch" 2>/dev/null; then
        echo "HID battery patch already applied"
    elif git -C "$qmk_home" apply "$patch"; then
        echo "applied HID battery patch (undo: git -C $qmk_home apply -R $patch)"
    else
        echo "HID battery patch does not apply to this QMK version; the keyboard still builds without it." >&2
        exit 1
    fi
fi
