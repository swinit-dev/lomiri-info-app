<p align="center">
  <img src="assets/logo.svg" width="128" alt="Info">
</p>

<h1 align="center">Info</h1>

<p align="center">
  A read-only system information app for the Lomiri ecosystem.<br>
  One codebase for Lomiri Desktop (<code>.deb</code>) and Ubuntu Touch (<code>.click</code>).
</p>

> **Unofficial.** This is an independent, open source project. It is not an official UBports or Lomiri application and is not affiliated with them.

## Overview

Info shows what is running on your device: the operating system, the hardware, the display and the desktop environment. It is built with QML and the Lomiri UI Toolkit, follows the global Lomiri theme (light and dark) and adapts to desktop and touch screens.

The app only reads information. It does not change any system setting, does not use the network and does not download anything.

## Features

- Native Lomiri look and feel, using Lomiri UI Toolkit components
- Follows the system theme automatically, with no theme settings of its own
- Convergent layout for desktop and mobile, with touch support
- Distribution logo taken from the installed icon theme or pixmaps, with a generic icon as fallback
- Device name, including the marketing name on Ubuntu Touch devices
- **Copy** button that puts the whole report in the clipboard as plain text, handy for bug reports and support requests
- Rows without a value are hidden instead of showing placeholders

## Information shown

| Section | Content |
| --- | --- |
| Header | Distribution logo, name, version and codename, hostname |
| Operating System | Name, version, ID, kernel, architecture |
| Hardware | Device, processor, cores, threads, memory |
| Display | Resolution, screen name, monitor, when reported by the compositor |
| Desktop Environment | Name and session type |

## Where the data comes from

| Information | Source |
| --- | --- |
| Distribution | `/etc/os-release` (falls back to `/usr/lib/os-release`) |
| Kernel, architecture, hostname | Qt (`QSysInfo`) |
| Processor, cores, threads | `/proc/cpuinfo` |
| Memory | `/proc/meminfo` |
| Device name | `libdeviceinfo` when available, then DMI (`/sys/devices/virtual/dmi/id`), then `/proc/device-tree/model` |
| Display | Qt `Screen` |
| Desktop environment and session | `XDG_CURRENT_DESKTOP` and `XDG_SESSION_TYPE` |

On Ubuntu Touch the app runs confined by AppArmor, so `info.apparmor` lists the few files it needs to read through `read_path`. Click review flags this field, which means a manual review when publishing to the OpenStore.

## Tested on

| Target | System | Package |
| --- | --- | --- |
| Lomiri Desktop | Debian 13 (trixie), amd64 | `.deb` |
| Ubuntu Touch 24.04 | Xiaomi Redmi Note 8 (ginkgo), community port, arm64 | `.click` |

## Building

### Ubuntu Touch (`.click`)

Requires [Clickable](https://clickable-ut.dev/) 8 or newer and Docker.

```
clickable build --arch arm64
clickable install --arch arm64
clickable launch --arch arm64
```

Use `--arch armhf` for 32-bit ARM devices. `clickable desktop` runs the app on your computer, without AppArmor confinement.

`clickable.yaml` installs `libdeviceinfo-dev` in the build container, which is what provides the device name on Ubuntu Touch.

### Lomiri Desktop (`.deb`)

```
sudo apt install build-essential cmake qtbase5-dev qtdeclarative5-dev libdeviceinfo-dev \
    qml-module-lomiri-components qml-module-qtquick2 qml-module-qtquick-window2
cmake -B build -DCLICK_MODE=OFF
cmake --build build
./build/lomiri-info-app
```

`-DCLICK_MODE=OFF` is required for a desktop build. The default (`ON`) produces the click package layout.

`libdeviceinfo` is optional at build time. Without it, the device name falls back to DMI and the device tree.

To build and install the Debian package:

```
sudo apt install debhelper dpkg-dev
chmod +x debian/rules
dpkg-buildpackage -us -uc -b
sudo apt install ../lomiri-info-app_0.1.0_amd64.deb
```

## Project layout

```
.
├── CMakeLists.txt        build for both click and deb
├── clickable.yaml        Clickable configuration
├── manifest.json.in      click manifest template
├── info.apparmor         AppArmor profile for the click package
├── info.desktop.in       desktop entry template
├── qml.qrc               QML embedded in the binary
├── assets/               application icon
├── src/                  C++ backend: system information
├── qml/                  user interface
└── debian/               Debian packaging
```

The C++ backend (`src/`) exposes a read-only `SystemInfo` object to QML. The interface (`qml/`) is a single page built from a few small components.

## License

GNU General Public License v3.0. See [LICENSE](LICENSE).

## Author

swinit — swinit.dev@gmail.com
