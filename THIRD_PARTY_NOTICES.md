# Third-party notices

DSO-2100 Scope is free software under the GNU General Public License, version 2 or (at your
option) any later version: see `LICENSE`. Its source code is at
https://github.com/s-e-r-g/dso-2100usb.

The Windows package also contains the following third-party software. Their license texts are in
the `LICENSES` folder.

| Component | Version | License | In the package as | Source code |
|---|---|---|---|---|
| Qt (Core, Gui, Widgets, windows platform and style plugins) | 6.8.3 | LGPL-3.0 (`LICENSES/LGPL-3.0.txt`, which builds on `LICENSES/GPL-3.0.txt`) | `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `platforms/qwindows.dll`, `styles/qmodernwindowsstyle.dll` | https://download.qt.io/archive/qt/6.8/6.8.3/single/ |
| libusb | 1.0.27 | LGPL-2.1 (`LICENSES/LGPL-2.1.txt`) | linked into `dso2100scope.exe` and `dso2100diag.exe` | https://github.com/libusb/libusb/releases/tag/v1.0.27 |
| GCC runtime: libstdc++, libgcc | 13 (MinGW-w64) | GPL-3.0 with the GCC Runtime Library Exception 3.1 (`LICENSES/GCC-exception-3.1.txt`) | `libstdc++-6.dll`, `libgcc_s_seh-1.dll` | https://launchpad.net/ubuntu/+source/gcc-mingw-w64 |
| winpthreads (MinGW-w64) | 11 | MIT and BSD-3-Clause (`LICENSES/winpthreads.txt`) | `libwinpthread-1.dll` | https://launchpad.net/ubuntu/+source/mingw-w64 |

## Your rights under the LGPL

- **Qt** is used unmodified, as separate libraries. You may replace the Qt DLLs with your own build
  of Qt 6.8 and the program will use them.
- **libusb** is linked into the programs. Because the complete source of DSO-2100 Scope is
  published under the GPL, you can rebuild the programs with a modified libusb: see `README.md`
  in the source repository for the build.

## Not included

The scope's firmware belongs to its manufacturer and is not part of this software. The program
reads it from the user's own copy of the original driver (`dso21001.sys`) and keeps it on that
computer only.

The USB protocol was learned from oscope2100 by Guntars Lemps
(https://github.com/guntars-lemps/oscope2100, GPL-2.0); DSO-2100 Scope does not contain its code.
