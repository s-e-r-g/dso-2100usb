# dso-2100usb

**DSO-2100 Scope** is a desktop app for the **DSO-2100 USB** oscilloscope
(2 channels, 8 bit, 50 MS/s). It runs on Windows 10/11 and Linux.

## Features

- **Capture:** Run, stop, or take a single acquisition. Use Autoset to get a readable trace quickly.
- **Triggering:** Use software or hardware triggering to stabilize repetitive signals.
- **Measurements:** 16 automatic measurements with statistics, plus manual cursors.
- **Waveform display:** Averaging, persistence, and reference waveforms.
- **Signal analysis:** Channel math, FFT spectrum, and XY mode.
- **Export and calibration:** Save data as CSV or screenshots as PNG, and calibrate the zero level.

![DSO-2100 Scope in demo mode with two traces, trigger controls, and measurements](docs/dso-2100-scope-demo.png)

*DSO-2100 Scope in demo mode, with no oscilloscope connected. CH1 shows a square wave, CH2 shows an analog waveform, and the measurements panel displays live readings and statistics.*

The app loads the scope's firmware itself, so the original 32-bit Windows drivers and `fxload`
are no longer needed. You only bind WinUSB once on Windows, or install a udev rule on Linux, and
point the app once at the scope's original driver file, from which it reads the firmware:
**[docs/DRIVERS.md](docs/DRIVERS.md)**.

Free software under the **GNU GPL, version 2 or later** ([LICENSE](LICENSE)).

### Quick start on Windows

1. Download and run `dso2100scope-windows-setup.exe` from
   [Releases](https://github.com/s-e-r-g/dso-2100usb/releases). For a portable copy, download and
   unzip `dso2100scope-windows.zip`.
2. Plug in the scope; with [Zadig](https://zadig.akeo.ie) (Options > List All Devices) install
   **WinUSB** for USB ID **0547 1006**.
3. Start `dso2100scope.exe`. The first time, it asks for the scope's original driver file
   **`dso21001.sys`** (on the scope's CD, or in an old installation of its software) and reads
   the firmware from it. It then uploads the firmware and the scope comes back as **0547 1002**.
4. In Zadig install **WinUSB** for **0547 1002** ("EZ-USB Device"). The app shows
   "DSO-2100 connected".

Steps 2 to 4 are needed once per PC. Step-by-step details, what to expect and
troubleshooting: [docs/DRIVERS.md](docs/DRIVERS.md).

### Quick start on Ubuntu 24.04 (64-bit)

Download the `dso2100scope_*_amd64.deb` package from
[Releases](https://github.com/s-e-r-g/dso-2100usb/releases), then install it from the download folder:

```bash
sudo apt install ./dso2100scope_*_amd64.deb
```

Replug the scope to apply the included USB access rule. Open **DSO-2100 Scope** from the app menu
and select your copy of `dso21001.sys` when prompted.

Requirements and status: [docs/REQUIREMENTS.md](docs/REQUIREMENTS.md).
Coding style: [CODING_STYLE.md](CODING_STYLE.md).

## Use

Without a scope the app runs on simulated signals (Utility > Demo signals).

| Action | How |
|---|---|
| Time/div | mouse wheel, pinch, or Horizontal > Scale |
| V/div | Ctrl + wheel (last used channel), or the channel panel |
| Channel position | drag the coloured marker on the left edge |
| Trigger level | drag the orange marker on the right edge, or 50 % |
| Move in time | drag the screen; double-click resets the delay |
| Run/Stop, Single, Autoset, Clear | Space, S, A, C |

## Develop

Everything builds in the devcontainer (`.devcontainer/`, Ubuntu 24.04 + Qt 6.8 for Linux *and*
Windows + MinGW-w64), also when your PC runs Windows: the container builds the Linux program
natively and **cross-compiles the Windows `.exe`**. Open the folder in VS Code and choose
"Reopen in Container" (Docker Desktop with the WSL2 backend), then:

```bash
make help
```

```bash
make && make test && make windows
```

`make check` runs everything CI runs. The Makefile only names steps; the build itself is CMake
(`CMakePresets.json`: `linux`, `linux-debug`, `windows`, `windows-native`).

Third-party versions (Qt, libusb, aqtinstall, clang-format, clang-tidy) are pinned as `ARG`s in
`.devcontainer/Dockerfile`. `make check-thirdparties` shows newer upstream versions,
`make upgrade-thirdparties [LIB=qt]` writes them; then rebuild the container and `make check`.

The Windows build lands in `build/windows/dist/dso2100scope-windows.zip` (exe + Qt DLLs); the
folder `build/windows/dist/dso2100scope/` can be run straight from Windows Explorer, with the
scope on the Windows USB port.

Before committing: `cmake --build --preset linux --target format` (CI checks it).
CI (`.github/workflows/build.yml`) runs the same steps for both platforms and publishes both builds.
Pushing a `v*` tag runs the same checks and publishes the Windows installer and portable ZIP,
plus the Ubuntu 24.04 amd64 package, to GitHub Releases.
Tags with a suffix such as `v0.3.0-rc.1` publish a prerelease.

### Debugging

- **In the container** (default): F5 with "Debug (devcontainer, Linux)" builds the
  `linux-debug` preset and starts it under gdb. The window shows on the Windows desktop through
  WSLg. Demo signals work right away; for the real scope attach it to WSL with `usbipd`
  (docs/DRIVERS.md).
- **Native Windows**, for stepping through code with the scope on Windows USB: install Qt 6.8
  with the MinGW 13 kit (Qt online installer, includes gdb, CMake and Ninja) and the
  [libusb release](https://github.com/libusb/libusb/releases). Open the folder in VS Code
  *without* the container, put Qt's `mingw_64/bin` and `Tools/mingw1310_64/bin` on `PATH`,
  configure with `-DCMAKE_PREFIX_PATH=<Qt>/6.8.3/mingw_64 -DLIBUSB_ROOT=<libusb>` and use
  "Debug (Windows native)".
- **USB protocol trace**: set `DSO_USB_TRACE=1` to print every USB transfer to stderr.

## Layout

| Path | What |
|---|---|
| `src/core/` | portable logic: hardware model, trigger, measurements, FFT, Intel HEX |
| `src/hw/` | libusb backend (firmware upload + protocol) and the simulator |
| `src/app/` | acquisition thread, frame processing |
| `src/gui/` | main window and the scope screen |
| `tests/core/` | GoogleTest unit tests |
| `LICENSE`, `LICENSES/`, `THIRD_PARTY_NOTICES.md` | our license and those of the libraries in the Windows package |
| `60-dso2100.rules` | udev rule for Linux |
| `load-fw-and-run-app.sh` | old Linux helper using fxload (not needed any more) |

## License

DSO-2100 Scope is free software: you can redistribute it and/or modify it under the terms of the
GNU General Public License as published by the Free Software Foundation, either version 2 of the
License, or (at your option) any later version. It comes with no warranty. See [LICENSE](LICENSE).

The Windows package also contains Qt (LGPL-3.0), libusb (LGPL-2.1) and the MinGW runtime; their
licenses and source links are in [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

The scope's firmware and drivers belong to its maker and are **not** part of this project: the
app reads the firmware from each user's own copy of the driver.

## Credits and other software

The USB protocol was learned from [oscope2100](https://github.com/guntars-lemps/oscope2100) (GTK, Linux).
See also [OpenHantek](https://github.com/OpenHantek/openhantek) and
[sigrok](https://sigrok.org/wiki/Main_Page).
