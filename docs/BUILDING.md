# Building

All third-party dependencies (SDL3, SDL3_image, Dear ImGui, nativefiledialog-extended)
are fetched and built from source via CMake `FetchContent`, pinned to fixed
versions in the root `CMakeLists.txt`. There is nothing to install via a
system package manager for any of them — the only prerequisites are a C++20
compiler, CMake, and (recommended) Ninja.

## Prerequisites

### macOS (Apple Silicon or Intel)

- Xcode Command Line Tools (`xcode-select --install`) for Apple clang.
- CMake and Ninja: `brew install cmake ninja`.

### Linux

- A C++20 compiler (GCC 11+ or Clang 14+) and standard build tools
  (`build-essential` on Debian/Ubuntu, or the equivalent on your distro).
- CMake 3.21+ and Ninja (`apt install cmake ninja-build`, or your distro's
  equivalent).
- No `libpng`/`libjpeg`/`zlib`/`SDL3` dev packages are required at build time —
  SDL3_image is built with `SDLIMAGE_VENDORED=ON`, which compiles its own
  bundled copies of those from source.
- **Runtime** dependency: the native Open/Save file dialogs are built with
  `NFD_PORTAL=ON`, which talks to `xdg-desktop-portal` via D-Bus instead of
  linking GTK3 at build time. This means a desktop environment with
  `xdg-desktop-portal` (plus a backend for it, e.g.
  `xdg-desktop-portal-gtk` or `xdg-desktop-portal-kde`) must be running for
  the Open/Save buttons to work when the app is actually run on Linux. This
  is unavoidable — it is not a build-time system-package violation, just a
  genuine runtime requirement of portal-based file dialogs.

### Windows

- MSVC (Visual Studio 2022 Build Tools or later) for a C++20 compiler.
- CMake 3.21+. Ninja is optional (the Visual Studio generator also works).

## Build

The same commands work unchanged on all three platforms:

```sh
cmake -S . -B build -G Ninja
cmake --build build
```

Run the app:

```sh
./build/app/pixelart_app        # macOS/Linux
build\app\pixelart_app.exe      # Windows
```

Run the unit tests:

```sh
ctest --test-dir build --output-on-failure
```

## Notes for contributors

- **Never add a `find_package(SDL3 ...)` (or `SDL3_image`/`Dear ImGui`/`nfd`)
  call anywhere in this project.** The whole point of the FetchContent setup
  is that every platform builds the exact same pinned dependency versions
  from source. If a system copy of SDL3 happens to be installed (e.g. via
  Homebrew on macOS, or a distro package on Linux), a stray `find_package`
  could silently link against that instead of the vendored build, breaking
  reproducibility. `otool -L` (macOS) / `ldd` (Linux) on the built binary is
  a good way to double check no unexpected system library got linked.
- Dear ImGui is pinned to a specific commit SHA on its `docking` branch (not
  the branch name), so re-configuring doesn't silently pick up upstream
  changes. Bump it deliberately by resolving a new SHA via
  `git ls-remote https://github.com/ocornut/imgui.git docking`.
- This project has only been built and run on Apple Silicon macOS so far.
  The Linux and Windows configure/build/test steps above are expected to
  work unchanged based on how the CMake is structured (no
  platform-conditional logic anywhere in this project's own `CMakeLists.txt`
  files — see the four `FetchContent_Declare` blocks in the root
  `CMakeLists.txt`, none of which branch on `APPLE`/`WIN32`/`UNIX`), but
  this has not yet been verified on real Linux/Windows machines. The
  acceptance test for that verification is simply: does the "Build" section
  above succeed and does `ctest` pass, unchanged, on those platforms.
