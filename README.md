# Symbian^3 toolchain for Linux

GCC 12.1 + the Symbian^3 SDK v1.0 on x86_64 Linux, for native C++ apps (Nokia N8, C7, E7, 808).
A new build for Linux; it contains no code from `fieldops-dev/symbian3-toolchain`, which is no longer public.

## Download

The [latest release](https://github.com/RetroSym/symbian3-toolchain-linux/releases/latest) has the compiler, the host
tools and the C++17 library ready built, so you can skip the slow steps. It needs x86_64 Linux with glibc 2.38 or newer
(`ldd --version` shows yours), and make, perl, python3, unshield, unzip, curl and patch.

    tar xf symbian3-toolchain-linux-*-x86_64.tar.xz && cd symbian3-toolchain-linux-*-x86_64
    sh scripts/fetch-sdk.sh       # Nokia's SDK, 866 MB from archive.org, or from RetroArchive if that fails; not in the download
    sh scripts/install-sdk.sh

To pack a `.sis` you also need [ensymble](https://github.com/RetroSym/symbian-dev-kit) and Python 2; the example scripts look
for them in the folder named by `TOOLS` (see `examples/hello-s3/build.sh`).

The finished folder takes about 4 GB. Do not move it afterwards: `env.sh` holds its full path.

## Use

    . ./env.sh
    cd <project>/group && bldmake bldfiles && abld build gcce urel

Example with packaging: `sh examples/hello-s3/build.sh` makes `examples/hello-s3/dist/HelloS3.sis`.

C++98 is the default, because the SDK headers need it. For newer C++ with the standard library, see
"C++ standard library" below. For the newer language only, add this to the `.mmp`:

    OPTION GCCE -std=gnu++17

## C++ standard library

To use C++17 in a project:

1. Copy `tests/phone/group/stdcxx.mmh` next to your `.mmp`.
2. Add this line to the `.mmp`:

       #include "stdcxx.mmh"

`libstdcxx.lib` is linked into the program, so nothing extra is installed on the phone.
It uses the phone's own exception runtime: `TRAP`, `User::Leave` and C++ `try`/`catch` work together.

What differs from a PC:

- `current_exception()` copies the exception. Standard types and leaves are kept exactly; your own types become
  `runtime_error` or `bad_exception`. Use `make_exception_ptr()` to keep them.
- A leave may pass through `catch`, but rethrow it (`throw;`): only `TRAP` may end a leave. In the `catch`, read the
  code with `XLeaveException::Reason()`. `GetReason()` hangs the thread there; it is for `TRAP` only.
- `uncaught_exceptions()` returns 0 or 1.
- `long double` is `double`. Only the "C" locale exists.
- `std::thread` gets a 64 KB stack.
- A single `new` of 1 GB or more ends the program (a rule of Symbian's heap); below that, failure gives `bad_alloc`.
- `steady_clock` counts in 1 ms steps.

## Qt

`tests/phone/group/s3qt.mmp` builds a Qt 4.7 app without qmake. Qt needs the app's registration files
(`_reg.rss` and `.rss`); without them `QApplication` ends the program at once.

## Tests

    sh examples/hello-s3/build.sh
    sh tests/phone/build.sh      # makes tests/phone/dist/S3Tests.sis

Install it and open "S3 tests". It checks the standard library, a DLL, OpenGL ES 2 and Qt 4.7, and writes
`E:\s3test.txt`. All 74 checks pass on a Nokia 808 (26 December 2026). The Qt test needs a Qt 4.7 `moc` for Linux (set `MOC`).

## Build from source

    sh scripts/fetch-sources.sh
    sh scripts/fetch-sdk.sh           # 866 MB, archive.org or RetroArchive
    sh scripts/build-host-tools.sh
    JOBS=2 sh scripts/build-gcc.sh    # the slow step; about 1 GB of memory per job
    sh scripts/install-sdk.sh
    JOBS=2 sh scripts/build-libstdcxx.sh   # GCC's C++ standard library

Needs: gcc/g++, make, perl, unshield, unzip, curl, git, flex, bison. Packaging also needs ensymble and Python 2.

## Limits

- No `makesis`/`signsis` (they need OpenSSL 1.0); ensymble makes the `.sis`.
- Nokia's `qtmain.lib` works only with the RVCT compiler; compile `tests/phone/qtmain/*.cpp` into the app instead.
- The Nokia SDK is proprietary (`sdk/Nokia_EULA.txt`). Do not redistribute `downloads/` or `sdk/`.
- GCC4Symbian is CC BY-NC 4.0; `build-gcc.sh` follows its recipe and uses its files.
- Tested on a Nokia 808 only. The N8, C7 and E7 run Symbian^3 too, but have not been tried.

For S60 3rd Edition phones (N79, N82), use
[symbian-s60v3-toolchain](https://github.com/RetroSym/symbian-s60v3-toolchain).

## Support

This toolchain is free. If it is useful to you, you can support its development.

[![Support on Patreon](https://img.shields.io/badge/Support%20on-Patreon-F96854?style=for-the-badge&logo=patreon&logoColor=white)](https://www.patreon.com/c/manojanasuri)

## Credit

If you build on this, a link back to this repository is appreciated.

## License

MIT, see `LICENSE`. Files taken from GCC, GnuPoc and Qt keep their own licences, see `THIRD-PARTY.md`.
