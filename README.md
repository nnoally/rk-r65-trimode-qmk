# Royal Kludge R65 tri-mode on upstream QMK

Open firmware for the **Royal Kludge R65 tri-mode** (USB + 2.4 GHz dongle + Bluetooth),
built on **upstream QMK** with the GPL wireless driver used by Westberry / Hangsheng boards.
USB, 2.4 GHz and Bluetooth (BLE) all work, and VIA works over USB and through the dongle.

> [!IMPORTANT]
> **Tested only on an ISO R65 tri-mode** (the UK/French ISO unit, stock firmware
> `rk839uk_3m_via_v14`). The matrix positions, the `LAYOUT` macro, the default keymap and
> the LED map were all recovered from that ISO firmware: the extra key next to Left Shift
> (`KC_NUBS`), the ISO Enter at matrix (2,13) and `#` (`KC_NUHS` position) at (2,12).
> On an **ANSI** R65 tri-mode, the PCB is probably the same but the layout, keymap and
> LED map need to be adapted, and that hasn't been tested.

The stock firmware is QMK too, but RK only publishes sources for the wired R65.
The wireless R65 links a closed `bts lib` for the radio module, and RK has not published
its source (see [qmk/qmk_firmware#24085](https://github.com/qmk/qmk_firmware/issues/24085)).
This port replaces that closed library with the open driver. Only the radio module and the
dongle keep their own (closed) firmware, and you never need to flash those.

## Supported hardware: check yours first

| | |
|---|---|
| Keyboard | Royal Kludge R65 tri-mode, **ISO layout (tested)**, RGB (internal name `rk839`, stock fw `rk839uk_3m_via_v14`) |
| USB ID (normal mode) | `342d:e47f` "Hangsheng R65" |
| USB ID (bootloader) | `342d:dfa0` "Westberry Tech. WB Device in DFU Mode" |
| MCU | Westberry WB32FQ95, `wb32-dfu` bootloader |
| Radio | separate module on UART3 (C10/C11, 115200), "RK2.4G Dongle" receiver |

**Don't flash this on another R65.** The wired R65 (`e453`/`e481`, 5×15 matrix) and the
wired-only community firmwares use a different PCB. An ANSI tri-mode R65 probably uses the
same PCB with a different layout, but that is untested.

## What is in here

```
keyboards/rk/r65_trimode/    the keyboard (based on Hangsheng's rk/r75_pro code by sdk66)
keyboards/linker/wireless/   radio-module UART driver (Su @isuua, GPL-2.0), ported to current QMK
tools/r65-battery            print the battery level (USB or 2.4G dongle), no root needed
tools/r65-battery-uhid       daemon: shows the 2.4G battery in UPower / KDE / GNOME
tools/r65-battery.service    systemd unit for the daemon
install.sh                   symlinks the two folders into a QMK checkout
```

## Build

```sh
qmk setup                                  # upstream QMK, tested with 0.34.8
./install.sh ~/qmk_firmware                # symlinks keyboards/rk/r65_trimode and keyboards/linker/wireless
qmk compile -kb rk/r65_trimode -km default
```

Optional, **native battery over the USB cable**: `./install.sh --hid-battery ~/qmk_firmware`
also applies `patches/qmk-hid-battery.patch` to QMK core (48 lines; it adds an optional
`HID_BATTERY_ENABLE` feature). The keyboard enables it automatically when the patch is there,
and still builds on unpatched QMK without it. Undo it with
`git -C ~/qmk_firmware apply -R patches/qmk-hid-battery.patch` (or before `git pull` if it
conflicts).

## Flash

You need [wb32-dfu-updater](https://github.com/WestberryTech/wb32-dfu-updater)
(Arch: AUR `wb32-dfu-updater_cli-git`, which also needs `ninja`) and the
[QMK udev rules](https://github.com/qmk/qmk_udev) (`util/install_udev.sh`).

1. **Back up the stock firmware first.** Put the keyboard in bootloader mode (see below), then:
   ```sh
   wb32-dfu-updater_cli -U stock-backup.bin -Z 70368 -s 0x08000000
   ```
   Do **not** use `-t` (toolbox mode), which can disable read protection and erase the chip.
   On the unit this port was made from, the readback was byte-identical to RK's
   `rk839uk_3m_via_v14` file. RK's stock file is not redistributed here.
2. Flash and restart:
   ```sh
   wb32-dfu-updater_cli -D rk_r65_trimode_default.bin && wb32-dfu-updater_cli -R
   ```
3. To go back to stock, do the same with your backup.

**Bootloader mode**, by any of these:
- **from the PC**: VIA command `0x0B` on the raw HID interface (usage page `0xFF60`). Both
  the stock firmware and this one accept it;
- Fn + Right Shift + Esc;
- hold Esc while plugging the cable in (this also resets settings);
- the reset button under the PCB.

Flashing works over the USB cable only, not through the dongle.

## Usage

| Keys | Action |
|---|---|
| Mode switch | USB / 2.4G / BT |
| Fn+Q / W / E | BT device 1 / 2 / 3. **Hold 3 s** to pair (key blinks red / blue / green) |
| Fn+P | 2.4G. **Hold 3 s** to pair the dongle (P blinks white, then stays white about 2 s on success) |
| Fn+Enter | show battery on keys 1..0 |
| Fn+# / Fn+K / Fn+arrows | RGB effect / colour / brightness (up, down) and speed (left, right) |
| Fn+B | toggle NKRO |
| Fn+G | game mode on/off (see below) |
| Fn+Left Win | Win key lock (Win key goes dark, middle indicator LED on) |
| Fn+Space (hold) | factory reset (EEPROM) |
| Knob | volume |
| Ctrl / Shift / Meta / Fn + knob | screen brightness / horizontal scroll / KDE virtual desktop / backlight |
| Knob press | 1 click mute, 2 next track, 3 previous track, hold play/pause |

Key names are for the US legends; on an AZERTY host, Fn+# is the `*` key left of Enter and Fn+K
the `;` key. Caps Lock lights the Caps Lock key white.

**Game mode** (Fn+G, off at every start-up):
- SOCD "last input wins" on the movement keys Q/D and Z/S (A/D and W/S on QWERTY): with both keys
  of a pair held, only the last one pressed counts, and releasing it gives the other back. SOCD is
  banned in some games (Counter-Strike 2);
- faster matrix scan (10 µs settle time per column instead of 30 µs);
- Win key and Caps Lock blocked;
- NKRO forced on (the Fn+B setting comes back on leaving);
- on battery, no dimming, no LED cut-off and no deep sleep while idle (still asleep on a flat battery);
- lighting: Esc, 1–5, Tab, A Z E R, Q S D F, left Shift, W X C, left Ctrl, left Alt and Space in
  red at the current brightness, every other key white at a quarter of it, Win and Caps Lock dark.

The keymap is the stock one, recovered from the stock firmware, with these changes: the Mac layout
switch (Fn+S) is removed (a saved Mac default layer is reset to Windows at boot) and the knob
press is a tap dance. Caps Word is off (`CAPS_WORD_ENABLE = no` in the keymap's `rules.mk`):
in games a double tap on Shift turned it on and letters went out shifted. Set it to `yes` to get
it back (double tap Shift), tuned for a French AZERTY host layout (`caps_word_press_user` in
`keymap.c`). Keymaps can be edited with VIA, also through the dongle. VIA keeps its stored
keymap across flashes made the same day (its EEPROM magic is the build date), so a new default
keymap only shows up after a factory reset or a flash built on another day.

The default lighting is "Solid reactive" in light blue (pressed keys shift to violet and fade
back). With the cable plugged in, brightness goes to maximum; unplugging restores your brightness
(and keeps any colour you picked meanwhile).

### Charge LED

The small LED between Fn and Left, driven even when the backlight is off:

| State | LED |
|---|---|
| charging | 2 s cycle, lit for a share equal to the battery level (a gauge filling up) |
| cable in, full | steady on |
| on battery, <= 15 % | short flash every 3 s (every 1 s at <= 5 %) |
| otherwise | off |

The stock red blink of the Win key on low battery is removed.

### Sleep on battery

In 2.4G/BT with the cable unplugged, after no key press or knob turn:

| Idle | What happens | Wake |
|---|---|---|
| 1 min | backlight dims to 1/4 | instant, any key/knob |
| 3 min | backlight off, LED power cut | instant, any key/knob |
| 10 min | deep sleep (MCU stop) | any key, **knob turn** or plugging the cable; the mode key blinks until reconnected |

Over USB, or while charging, the keyboard never dims or sleeps on its own (it follows the PC's
USB suspend). Timings are `HS_IDLE_DIM_TIMEOUT`, `HS_IDLE_OFF_TIMEOUT` and `LPWR_TIMEOUT` in
`config.h` (0 disables a stage). Knob wake watches phase A (B6) only, as B7 shares EXTI line 7 with
the cable detect (A7), so it can take one or two detents.

### VIA

This keyboard is not in VIA's keyboard list, so [usevia.app](https://usevia.app) shows
"not recognized" until you load its definition once:
1. open usevia.app in a Chromium-based browser (WebHID); on Linux the QMK udev rules give access;
2. Settings → enable **Show Design tab**;
3. Design → **Load Draft Definition** → `via/r65_trimode.json`;
4. Configure → authorize "R65 Tri-mode" (or "RK2.4G Dongle" in 2.4G).

The definition has the ISO layout, the knob (rotation can be remapped), the RGB matrix
lighting menu and the keyboard's own keycodes (BT1–3, 2.4G, USB, battery, …) under "Custom".

## Battery level on the PC

| Mode | How the OS sees the battery |
|---|---|
| Bluetooth | native: BLE Battery Service of the radio module |
| USB cable | native with the HID battery patch (Linux; level + charging), else via the daemon |
| 2.4G dongle | via the `r65-battery-uhid` daemon (the dongle can't declare a battery) |

- **Bluetooth**: the radio module exposes the standard BLE Battery Service. UPower and
  desktops show it natively, so you need nothing here.
- **USB cable, with the patch**: the firmware declares a standard HID battery on its shared
  endpoint (Generic Device Controls / Battery Strength 0–100 %, Battery System / Charging bit,
  same report as [qmk-armed](https://github.com/backflipinc/qmk-armed) for the IO Type 84 Pro).
  The Linux kernel (`hid-input`) creates a `power_supply`, and UPower/KDE show it with no daemon.
  The report is sent on connection (it also answers the kernel's GET_REPORT), on change and
  every minute. Windows and macOS ignore this usage for keyboards.
- **2.4G dongle**: the dongle declares no HID battery, so the OS can't see the level.
  This firmware adds a VIA custom value (`id_custom_get_value`, channel 0, value id `0x05`)
  that returns `[percent, charging]`. It works over USB and through the dongle.
  - `tools/r65-battery` prints it (`--json` gives a waybar-style object). It needs no root
    with the QMK udev rules.
  - `tools/r65-battery-uhid` mirrors it into a virtual HID battery (`/dev/uhid`), so UPower
    and the KDE battery applet show "R65 Tri-mode" like any wireless keyboard. When the
    keyboard already reports its battery natively (cable + patch), the daemon steps aside. It keeps the
    last value while the keyboard sleeps, and removes the battery when the dongle is unplugged
    (or after 2 h without an answer). It runs as root, sandboxed by the unit. To install it:
    ```sh
    sudo install -m 755 tools/r65-battery-uhid /usr/local/bin/
    sudo install -m 644 tools/r65-battery.service /etc/systemd/system/
    sudo systemctl daemon-reload && sudo systemctl enable --now r65-battery.service
    ```

## How the port was made

The wireless R65 PCB turned out to be a close derivative of the **R75 Pro**, whose source
Hangsheng published. These values were recovered from the stock firmware by disassembling it
(ChibiOS PAL line constants, `_pal_lld_setgroupmode` calls, `g_led_config` and keymap tables):

- matrix 5×16 ROW2COL. Cols `C0 C1 C2 C3 A6 B10 B11 B12 B13 B14 A10 C6 C7 C8 C9 C4`, rows `A1 A2 A3 A4 C13`;
- UART3 on C10/C11 (AF7) at 115200. The radio protocol matches the open driver: `A1`/`A6`/`B3`/`B4`
  frames, `61 0D 0A` ack, `5A`..`5D`/`60`/`AF` replies;
- WS2812 on B15 (SPI), 67 LEDs (layout and coordinates copied from stock), external SPI flash
  (CS C12) for wear leveling, knob on B6/B7;
- power and status pins: LED power A5, cable detect A7, charge full A15, LED boost D2,
  USB enable B1, knob common B8 (kept low), indicator LEDs Caps C5 / Win lock A8 / charging B0
  (the three small LEDs at the bottom).

The R65 differs from the R75 Pro where it matters:
- the mode switch pins are swapped (C15 = BT, C14 = 2.4G);
- the knob direction is flipped;
- the indicator LED indexes are different;
- C4 is a matrix column, not the Caps LED;
- B8 is the knob's common return, not a charging LED: driven high on battery (as on the R75 Pro)
  it left the knob dead over 2.4G/BT. The charging LED is B0.

Changes to the vendor code for current QMK (0.34):
- `gpio_*` API and `RM_*` keycodes;
- new eeconfig keymap API, and `EECONFIG_USER_DATABLOCK` from `nvm_eeprom_eeconfig_internal.h`;
- `usb_device_state_set_protocol()` instead of `keyboard_protocol`;
- raw HID over wireless through `host_driver_t.send_raw_hid` instead of the vendor's
  `__LINE__` macro hack;
- dongle names sent as ASCII to modules older than v48. Before this, they showed up as `H` / `R`;
- when going back to USB, the USB stack restarts with the D+ pull-up off, then connects. Before,
  the host's first enumeration timed out (~5 s) or the keyboard stayed dead until replugged.

Added on top: VIA bootloader jump (`0x0B`), the VIA battery value, and the optional native
USB HID battery.

## Known limitations / TODO

- Only tested on one **ISO** unit. ANSI is untested: it needs its own `LAYOUT`, keymap and LED map.
- The RGB "record" feature (per-key colours, from the R75 Pro code) is kept but barely tested.
- The new dongle name is sent when you pair the dongle again (Fn+P held).

## Credits and license

- [QMK](https://github.com/qmk/qmk_firmware), GPL-2.0-or-later.
- Wireless driver `linker/wireless`: Su (@isuua) and JoyLee (@itarze), GPL-2.0-or-later, from
  [WestberryTech/qmk_westberry](https://github.com/WestberryTech/qmk_westberry/tree/tri-mode)
  and [hangshengkeji/qmk_firmware](https://github.com/hangshengkeji/qmk_firmware).
- R75 Pro keyboard code: sdk66 (@sdk66), GPL-2.0-or-later.
- Community R65 research: [roperscrossroads/r65-variants](https://github.com/roperscrossroads/r65-variants),
  [irfanjmdn/r65](https://github.com/irfanjmdn/r65), [iamdanielv/kb_rk_r65](https://github.com/iamdanielv/kb_rk_r65).

This repository is distributed under the GNU GPL v2 or later (see `LICENSE`).
It is not affiliated with Royal Kludge, Hangsheng or Westberry, and you flash it at your own risk.
