# DualSense Controller

A fast, zero-Electron native **C11 + Qt 6 QML** controller suite for the **Sony PlayStation 5 DualSense** and **DualSense Edge** on Linux — with built-in **Xbox 360** & **DualShock 4** virtual gamepad emulation, adaptive trigger studio, audio-to-haptics, and live telemetry.

> Built for Linux users who wanted a real native tool without Electron RAM tax or Wine wrappers. *(I use Arch btw.)*

---

## Features

- **100% Native Stack (Zero Electron / Zero Node.js):** Low-level C11 `hidraw` / `hidapi` hardware engine paired with a hardware-accelerated **Qt 6 QML** UI (~1000Hz input polling loop, minimal CPU & memory footprint).
- **USB & Bluetooth First-Class Support:** Automatically distinguishes USB (`1000Hz`) and Bluetooth (`250Hz`) connections, calculating IEEE 802.3 **CRC32** checksums (`0xA2` seed) transparently for Bluetooth output packets.
- **Virtual Controller Emulation (`/dev/uinput`):**
  - **Microsoft Xbox 360 (XInput)** mode for games & Proton titles lacking native DualSense support.
  - **Sony DualShock 4** mode (`0x8111` `bcdHID` mapping compatible with modern Linux & browsers).
  - **Native Pass-Through** mode for direct DualSense input.
- **Adaptive Trigger Studio + Motor Safe-Zone Lock:**
  - Full control over `Off`, `Feedback` (spring), `Weapon` (semi-auto break), `Machine` (auto recoil), `Bow` (draw & snap), and `Galloping` effects.
  - Built-in **Motor Safe-Zone Lock (Max 6)** enabled by default to protect internal trigger gears from premature wear, with an explicit toggle to unlock levels 7–8.
- **Audio-to-Haptics & Dual-Motor Rumble:** Routes rear channels (channels 3 & 4) over PipeWire for USB voice-coil haptics without hijacking headphone audio, plus standard HID rumble over USB & Bluetooth.
- **Bilingual UI (EN / TR):** Live in-app language switcher pill (**English default**, **Turkish** secondary) with instant UI translation.
- **Battery and Bluetooth power saving:** A desktop notification warns when a discharging controller drops below 15%. Bluetooth controllers power off after 15 minutes without button, stick, trigger, or touchpad input by default; choose 5–60 minutes or disable it in the tray menu. The setting is saved.
- **System Tray:** Close or minimize the window to keep the controller and emulation running in the background. Use the tray menu to view battery and active emulation, reset the controller, reopen the window, or quit. If no system tray is available, the window closes normally. Wayland desktops may require a tray/status notifier extension.
- **Game Profiles & Instant Stock Reset:** One-click presets (*The Last of Us*, *FPS Tactical*, *Gran Turismo*, *Spider-Man*) and a global **Reset to Stock** button.
- **Standalone CLI (`dualsense-ctl`):** Lightweight terminal binary for scripting triggers, LEDs, emulation, and live ASCII telemetry monitoring.
- **Cross-Platform Ready Engine Core:** Clean platform abstraction (`src/virtual_controller.c` + `virtual_controller_linux.c` / `virtual_controller_win.c` stub for ViGEm).

---

## Quick Start (AppImage)

1. Download **`DualSense-Controller-x86_64.AppImage`** directly from the [Latest Release](https://github.com/sudofurkanbey/dualsense-controller/releases/latest) (or build it yourself with `make appimage`).
2. Make it executable and run:
   ```bash
   chmod +x DualSense-Controller-x86_64.AppImage
   ./DualSense-Controller-x86_64.AppImage
   ```

### Linux Permissions (`udev` & `uinput`)

To allow non-root access to DualSense HID devices and `/dev/uinput` virtual controller emulation:

```bash
sudo cp udev/70-dualsense.rules /etc/udev/rules.d/
sudo udevadm control --reload-rules && sudo udevadm trigger

# For /dev/uinput access without root (add your user to the input group or load uinput)
sudo modprobe uinput
sudo usermod -aG input "$USER"
```

---

## Building from Source

### Arch Linux *(I use Arch btw)*

Install directly as a native Arch package (includes `dualsense-controller`, `dualsense-ctl`, `.desktop` entry, icon, and `udev` rules):
```bash
git clone https://github.com/sudofurkanbey/dualsense-controller.git
cd dualsense-controller/packaging/aur
makepkg -si
```

Or install build dependencies manually:
```bash
sudo pacman -S --needed base-devel qt6-base qt6-declarative hidapi systemd-libs
```

### Ubuntu / Debian
```bash
sudo apt install build-essential qt6-base-dev qt6-declarative-dev libhidapi-dev libudev-dev
```

### Fedora
```bash
sudo dnf install gcc gcc-c++ make qt6-qtbase-devel qt6-qtdeclarative-devel hidapi-devel systemd-devel
```

### Compile Binaries (CLI + GUI + Static Library)
```bash
make -j$(nproc)
```

Launch the GUI or CLI:
```bash
./build/dualsense-controller
./build/dualsense-ctl --help
```

### Build Portable AppImage
```bash
make appimage
# Output: build/DualSense-Controller-x86_64.AppImage
```

---

## CLI Usage (`dualsense-ctl`)

```bash
# List connected DualSense / DualSense Edge controllers
./build/dualsense-ctl list

# Live ASCII controller telemetry monitor
./build/dualsense-ctl monitor

# Start virtual Xbox 360 or DualShock 4 emulation at 1000Hz
./build/dualsense-ctl emulate x360
./build/dualsense-ctl emulate ds4

# Set lightbar RGB & apply adaptive trigger effect
./build/dualsense-ctl led 0 112 209
./build/dualsense-ctl trigger weapon right 2 6 6
```

---

## Project Structure

```text
dualsense-controller/
├── Makefile                        # Unified CLI, GUI & AppImage build system
├── dualsense-controller.pro        # Qt 6 QMake project file
├── CMakeLists.txt                  # C library + CLI CMake build
├── LICENSE                         # MIT License
├── packaging/
│   ├── aur/                        # Arch Linux PKGBUILD & .SRCINFO
│   ├── dualsense-controller.desktop
│   └── dualsense-controller.svg
├── scripts/
│   └── build-appimage.sh           # AppImage bundler (linuxdeploy + qt plugin)
├── udev/
│   └── 70-dualsense.rules          # Non-root hidraw permissions (USB & BT)
├── include/dsx/                    # Core C public headers & HID protocol structs
├── src/                            # C11 HID engine, CRC32, uinput, CLI & Qt C++ backend
└── qml/                            # Qt 6 QML UI + EN/TR i18n dictionary
```

## License

Released under the [MIT License](LICENSE).
