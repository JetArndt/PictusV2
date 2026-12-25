# Linux and macOS Support Plan

Pictus V2 is currently a **Windows-first** release, with an **experimental
Linux x86_64 `.deb` preview**. This document describes the path to first-class
Linux and macOS builds while keeping Windows as the reference platform.

## Current Linux preview status

- Builds on Debian 13 (Trixie) x86_64 with wxWidgets 3.2 (GTK3), OpenGL/GLEW,
  the system image libraries, GLib/GIO, and Rust/Cargo.
- Packages as `releases/pictus-v2_1.7.0_amd64.deb` and
  `releases/pictus-v2_1.7.0_x86_64.flatpak`.
- Both packages were tested by installing them and launching the app under
  Xvfb with Mesa software OpenGL in a VirtualBox VM. The Flatpak bundle was
  also tested via uninstall + fresh install from the `.flatpak` bundle.
- Flatpak manifest: `packaging/flatpak/io.github.jetarndt.PictusV2.yml`
  (GNOME 50 runtime, bundled EGL-enabled GLEW, GLU, wxWidgets 3.2.8, Boost
  headers, and the Pictus V2 Rust/C++ build).
- The expanded Rust core (Lanczos3, color/palette, geometry, bitstream, and
  matrix helpers) was rebuilt into both Linux packages; `illaTest` passes
  71/71 and the app still renders correctly under Xvfb.
- Linux fallbacks currently implemented: theme colors without Win32 DWM,
  solid window background (see-through falls back to solid), native file ops,
  desktop launcher/icon, and default application opening for the file manager.
- Still Windows-only or placeholder on Linux: folder-change monitoring (stub),
  single-instance file forwarding (second-instance open is not forwarded yet),
  wallpaper setting, and native desktop integration polish.

## Goals

- Build and run the full image viewer on Linux (x64 and arm64) and macOS (Intel
  and Apple silicon).
- Keep the existing wxWidgets UI, OpenGL renderer, `illa` codecs, and Rust
  `pictus_core` filters; avoid a second UI implementation.
- Match Windows behavior for decoding, zoom/rotation, keyboard/mouse controls,
  settings, and dark mode.
- Use native platform integration for file opening, recent files, wallpaper, and
  desktop/trash behavior.
- Ship signed/notarized macOS and reproducible Linux packages from CI.

## Current portability snapshot

| Component | Current state | Work needed |
|---|---|---|
| `rust/pictus_core` | `no_std`, C ABI, no OS dependencies; pixel filters, Lanczos3, color/palette, geometry, bitstream, matrix math | Add cross-target builds and fuzzing tests |
| `source/deps/illa` | Mostly portable C++17 imaging code | Audit path/encoding uses, compile with sanitizers, add Linux/macOS codec tests |
| `source/deps/orz` | Has Windows and partial Linux folders; macOS missing | Finish Linux folder monitoring and file ops; add macOS implementations |
| `source/Pictus` | wxWidgets UI with several Win32 files | Split platform-specific code behind CMake guards and add POSIX/macOS equivalents |
| `source/PictThumbs` | Windows COM shell thumbnail provider | Keep Windows-only; add Linux/macOS thumbnail integrations separately |
| `source/deps/Metadata` | Portable C++ | Build and test on Linux/macOS |
| Packaging/CI | Windows static exe, Inno Setup installer, Linux `.deb` and Flatpak | Add GitHub Actions matrix and macOS app bundle |

### Known platform-specific areas

- **Window composition** (`window_composition.cpp`) uses Win32 layered windows
  and a `#FF00FF` chroma key for see-through mode.
- **Theme integration** (`theme.cpp`) uses `uxtheme.dll` and `dwmapi.dll`.
- **Single-instance IPC** (`ipc_client.cpp`, `ipc_server.cpp`) uses
  `FindWindowW`/`WM_COPYDATA`.
- **File manager / wallpaper** (`filemanager.cpp`, `wallpaper.cpp`) use Explorer
  and `IActiveDesktop`.
- **Rendering helpers** (`w32_renderer.cpp`, `w32_*`) are Win32-named but the
  OpenGL context already uses wxWidgets `wxGLCanvas`/`wxGLContext`; verify and
  simplify the naming/wrappers rather than rewriting the renderer.
- **`orz` platform layer**: Windows implementations exist in `orz/Win32`; Linux
  has partial `fileops_linux.cpp`, `linux_folder_monitor.cpp` (currently a stub),
  and `sysinfo_linux.cpp`. macOS needs `FSEvents`/`NSFileManager` equivalents.
- **Build system**: `source/Pictus/CMakeLists.txt` lists all Win32 and Windows
  resource files unconditionally; `PictThumbs` is Windows-only.

## Phased plan

### Phase 0 — Build isolation and CI (1–2 weeks)

1. Guard Windows-only targets/sources in CMake (`PictThumbs`, `.rc` files,
   Win32 sources, installer) with `if(WIN32)`.
2. Add `CMakePresets.json` for `windows-x64`, `linux-x64`, `linux-arm64`,
   `macos-x64`, and `macos-arm64`.
3. Add a GitHub Actions matrix (Windows, Ubuntu, macOS) that configures, builds
   `orz`, `illa`, `Metadata`, and `pictus_core`, and runs unit tests.
4. Add compiler warning-as-error jobs and a Linux job with ASan/UBSan.
5. Make the Rust target/link name discoverable per platform instead of assuming
   `rust/release/libpictus_core.a`.

### Phase 1 — Portable foundation (`orz`) (2–4 weeks)

1. Complete Linux support:
   - Implement `FolderMonitorLinux` with `inotify` (with a polling fallback).
   - Implement `IO::Rename`, `FileDelete`, `FileRecycle`, path helpers, and
     UTF-8 filename handling.
   - Add tests for folder monitoring, file rename/delete, and path splitting.
2. Add macOS implementations:
   - Folder monitoring with `FSEvents` or a polling fallback.
   - Trash/delete via `NSFileManager` or the FreeDesktop trash specification.
   - Platform info and default config paths under `~/Library/Application Support`.
3. Replace any remaining `std::filesystem::u8path` assumptions with a clear
   UTF-8 path policy (Linux bytes vs. Windows UTF-16).
4. Verify `orzTest` passes on Linux/macOS; fix existing Windows folder-test
   assumptions at the same time.

### Phase 2 — Imaging and metadata (2–3 weeks)

1. Build `Metadata` and `illa` on Linux/macOS with system or bundled
   libjpeg/libpng/libtiff/libwebp/zlib.
2. Run the full codec comparison suite on both platforms; add ASan/UBSan and
   regression tests for malformed files (zero-sized PNG, truncated PSD/PCX/XYZ,
   malformed BMP RLE, WebP demux failures, TIFF conversion, etc.).
3. Add Rust unit/fuzz targets for the C ABI pixel filters and verify
   `x86_64-unknown-linux-gnu`, `aarch64-unknown-linux-gnu`, and macOS targets.
4. Audit the remaining C++ filters; bilinear, fixed rotations, Lanczos3,
   geometry, color/palette, bitstream conversion, and matrix helpers are
   already ported to Rust.

### Phase 3 — Viewer shell for Linux and macOS (4–6 weeks)

1. Make the `Pictus` target build on non-Windows:
   - Replace Win32 theme calls with `wxSystemAppearance` where possible, plus
     native dark-mode APIs (`NSAppearance` on macOS, GTK settings on Linux).
   - Implement window composition per platform: solid color everywhere; macOS
     native window transparency/vibrancy; Linux compositor ARGB where available,
     with a safe fallback to solid color when unavailable.
   - Replace `WM_COPYDATA` IPC with `wxSingleInstanceChecker` plus a local
     socket/`QLocalServer`-equivalent (Unix domain socket or named pipe), or
     D-Bus/NSDistributedNotificationCenter where appropriate.
   - Replace Explorer integration with `xdg-open` on Linux and `open -R` on
     macOS. Implement wallpaper via the FreeDesktop portal on Linux and
     `NSWorkspace` on macOS.
   - Remove Win32-only includes from shared headers; keep platform code in
     `Pictus/platform/win32`, `Pictus/platform/linux`, `Pictus/platform/macos`.
2. Verify OpenGL 3.3 core context creation through `wxGLCanvas` on GLX/EGL and
   macOS OpenGL (or Metal fallback if Apple removes OpenGL support).
3. Add platform tests for settings load/save, command-line file opening,
   single-instance behavior, clipboard copy, rename/delete, and window layout.

### Phase 4 — Packaging and release (2–3 weeks)

1. **Linux**: produce an AppImage and/or `.tar.gz`, plus a Flatpak manifest.
   Bundle or declare dependencies explicitly; test on Ubuntu/Fedora.
2. **macOS**: produce a universal `.app` bundle, code-sign and notarize it,
   package as a `.dmg`, and verify Gatekeeper acceptance.
3. **Windows**: keep the portable exe in `releases/`, ship the Inno Setup
   installer (`packaging/windows/PictusV2.iss`), and add optional code signing.
   The installer registers Pictus V2 for photo-app capabilities and can open
   Windows Default Apps settings.
4. Update the README with per-platform download buttons and artifacts, and add
   checksums to release notes.
5. Extend CI to produce and attach release artifacts for all supported targets.

### Phase 5 — Hardening and maintenance (ongoing)

- Run Linux/macOS sanitizer jobs on every pull request.
- Add continuous fuzzing for image codecs and Rust filters.
- Track dependency advisories and pin/build third-party libraries reproducibly.
- Keep the Windows release as the stable reference while Linux/macOS graduate
  from experimental to supported.

## Acceptance criteria for Linux/macOS

- CI builds and tests pass on Windows, Ubuntu, and macOS.
- The viewer opens PNG, JPEG, GIF, WebP, TIFF, BMP, PCX, TGA, PSD, PSP, WBMP,
  and XYZ files and matches the Windows output in the codec comparison suite.
- Core commands work: next/previous, random, zoom/pan, rotate, rename/delete,
  clipboard copy, fullscreen, settings persistence, dark mode.
- No platform-specific headers leak into shared targets.
- Release artifacts are downloadable from the README and reproducible in CI.

## Linux build and packaging (preview)

On Debian/Ubuntu, install the build dependencies:

```sh
sudo apt install build-essential cmake ninja-build pkg-config \
  libwxgtk3.2-dev libglew-dev libgl1-mesa-dev \
  libjpeg-dev libpng-dev libtiff-dev libwebp-dev zlib1g-dev \
  libboost-dev libglib2.0-dev cargo rustc python3 dpkg-dev
```

Build and package:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build --target Pictus
./packaging/linux/make_deb.sh build
```

The package is written to `releases/pictus-v2_<version>_<arch>.deb`.
`packaging/linux/make_deb.sh` uses `dpkg-shlibdeps` when available to generate
runtime dependencies and installs the `.desktop` file, icon, binary, and
copyright file.

### Flatpak package (preview)

Install the Flathub runtime/SDK and Rust SDK extension once:

```sh
flatpak remote-add --user --if-not-exists flathub https://flathub.org/repo/flathub.flatpakrepo
flatpak install --user flathub org.gnome.Platform//50 org.gnome.Sdk//50 \
  org.freedesktop.Sdk.Extension.rust-stable//25.08
```

Build, install, and package the Flatpak:

```sh
flatpak-builder --user --install --force-clean --disable-rofiles-fuse \
  build-dir packaging/flatpak/io.github.jetarndt.PictusV2.yml
flatpak run io.github.jetarndt.PictusV2
flatpak build-bundle --runtime-repo=https://flathub.org/repo/flathub.flatpakrepo \
  ~/.local/share/flatpak/repo releases/pictus-v2_1.7.0_x86_64.flatpak \
  io.github.jetarndt.PictusV2 master
```

Install the resulting bundle on another system with:

```sh
flatpak install --user ./pictus-v2_1.7.0_x86_64.flatpak
flatpak run io.github.jetarndt.PictusV2
```

The Flatpak module builds GLU, EGL-enabled GLEW, wxWidgets 3.2.8 with GTK3
OpenGL support, Boost headers, and Pictus V2 inside the GNOME SDK, then removes
development headers and static libraries before export.

## Windows installer and default photo app

Build the installer with Inno Setup 6 or newer:

```powershell
ISCC.exe packaging\windows\PictusV2.iss
```

The output is `releases/PictusV2-<version>-Setup.exe`. The installer copies the
standalone `Pictus V2.exe`, README, and license, creates Start Menu and optional
desktop shortcuts, runs `Pictus V2.exe --register-defaults` to register the
current executable under `HKCU\Software\PictusV2\Capabilities` and
`HKCU\Software\RegisteredApplications`, and calls `--unregister-defaults` on
uninstall. In the app, **Settings → Interface → Set Pictus V2 as default photo
viewer...** re-registers the current path and opens Windows Default Apps
settings. The installer and the silent install/launch/uninstall flow were
tested on Windows x64, including registry cleanup.

## Near-term checklist

- [x] Gate Windows-only CMake sources/resources and add cross-platform fallbacks.
- [x] Build Linux `Pictus` target with wxWidgets/OpenGL and package a `.deb`.
- [x] Install and smoke-test the `.deb` in a VM.
- [x] Build a Flatpak manifest and bundle; install and smoke-test the bundle in a VM.
- [x] Expand the Rust core with Lanczos3, color/palette, geometry, bitstream, and matrix helpers.
- [x] Build and test the Windows installer and photo-app registration flow.
- [ ] Implement Linux folder monitoring and POSIX single-instance forwarding.
- [ ] Add GitHub Actions matrix for Windows/Linux/macOS.
- [ ] Add macOS `orz` platform layer and `.app` packaging.
- [ ] Run codec suite with ASan/UBSan on Linux/macOS.
- [ ] Replace solid-only Linux see-through fallback with compositor-aware support.
