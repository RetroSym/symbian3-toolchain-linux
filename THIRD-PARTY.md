# Third-party parts

The MIT licence in `LICENSE` covers what was written for this repository. These files are not covered by it:

| Files | From | Licence |
|---|---|---|
| `libstdcxx/os/ctype_*`, `libstdcxx/patches/` | GCC 12.1 (libstdc++, libgcc) | GPL 3 with the GCC Runtime Library Exception (`libstdcxx/COPYING3`, `libstdcxx/COPYING.RUNTIME`) |
| `scripts/patches/elf2e32-undefined.patch` | GnuPoc's `elf2e32` | GPL 2 or later |
| `tests/phone/qtmain/` | Qt 4 (The Qt Company, Symbian Software Ltd) | BSD, text in the files |

The release download also contains built programs:

| Files | Licence and source |
|---|---|
| GCC 12.1, binutils 2.35 and their libraries | GPL 3 / LGPL; sources from gcc.gnu.org and ftp.gnu.org (`scripts/fetch-sources.sh`); the one changed file (`libgcov-driver.c`, in `src/GCC4Symbian`) and the build steps are in `scripts/build-gcc.sh` |
| `prebuilt/libstdcxx/` | GPL 3 with the GCC Runtime Library Exception; patches in `libstdcxx/`, steps in `scripts/build-libstdcxx.sh` |
| `elf2e32`, `elftran`, `genstubs`, `getexports`, `gendirective`, `mifconv` | GPL 2 or later; source in `src/gnupoc-package/tools`, changes in `scripts/build-host-tools.sh` |
| `rcomp`, `bmconv`, `uidcrc` | Symbian Example Source Code licence; source and `License.txt` in `src/gnupoc-package/tools` |
| `src/GCC4Symbian`, and `stdint.h` / `stdio.h` in `toolchain/arm-none-symbianelf/sys-include` | GCC4Symbian by fedor4ever, https://github.com/fedor4ever/GCC4Symbian, CC BY-NC 4.0 (non-commercial) |

This product includes software licensed from Symbian Ltd and its licensors (c) Symbian Ltd and its licensors 1998-2002.
No intellectual property rights in that code are transferred to you. This project is not endorsed by or connected with
Symbian Ltd.

The scripts download these; they are not in this repository:

- GCC, binutils and their libraries (GPL, LGPL)
- GnuPoc (GPL)
- GCC4Symbian by fedor4ever (CC BY-NC 4.0)
- Nokia's Symbian^3 SDK v1.0 (proprietary; do not redistribute it)
