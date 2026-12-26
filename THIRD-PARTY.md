# Third-party parts

The MIT licence in `LICENSE` covers what was written for this repository. These files are not covered by it:

| Files | From | Licence |
|---|---|---|
| `libstdcxx/os/ctype_*`, `libstdcxx/patches/` | GCC 12.1 (libstdc++, libgcc) | GPL 3 with the GCC Runtime Library Exception (`libstdcxx/COPYING3`, `libstdcxx/COPYING.RUNTIME`) |
| `scripts/patches/elf2e32-undefined.patch` | GnuPoc's `elf2e32` | GPL 2 or later |
| `tests/phone/qtmain/` | Qt 4 (The Qt Company, Symbian Software Ltd) | BSD, text in the files |

The scripts download these; they are not in this repository:

- GCC, binutils and their libraries (GPL, LGPL)
- GnuPoc (GPL)
- GCC4Symbian by fedor4ever (CC BY-NC 4.0)
- Nokia's Symbian^3 SDK v1.0 (proprietary; do not redistribute it)
