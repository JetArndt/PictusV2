# Pictus V2 Architecture

Pictus V2 is a C++17 Windows-first image viewer built on wxWidgets, OpenGL, and
header-only Boost utilities. Linux and macOS support is planned; see
[`PLATFORM_SUPPORT.md`](PLATFORM_SUPPORT.md). The codebase is split into a thin
platform shell, an application orchestration layer, reusable
foundation/imaging libraries, and a Windows Explorer thumbnail provider.

## Layers

| Layer | Location | Responsibility |
|---|---|---|
| Application | `source/Pictus` | wxWidgets entry point, viewer window, viewport, settings UI, image cache orchestration, OpenGL rendering, native IPC, window composition, clipboard, wallpaper, and platform glue. |
| Thumbnail provider | `source/PictThumbs` | COM in-process thumbnail handler for Windows Explorer. Uses the `illa` decoders and a restricted codec set. |
| Imaging library | `source/deps/illa` | Codec factories (`c_*`), image/surface model, metadata extraction, image composition (GIF/static), resampling and pixel filters. Hot pixel filters are delegated to the Rust `pictus_core` static library. |
| Rust core | `rust/pictus_core` | `no_std` Rust staticlib implementing ARGB pixel filters (brightness/contrast, gamma, solid-color blending, crossblend, premultiply, set-alpha, indexed color key, direct copy, nearest-neighbor scaling, bilinear scaling, fixed rotations/flips) exposed through a C ABI. |
| Metadata library | `source/deps/Metadata` | Format-neutral metadata document plus EXIF parsing/conversion. |
| Foundation library | `source/deps/orz` | Streams, file/folder access and monitoring, geometry/math, logging, localization, threading, and Win32/POSIX abstractions. |
| Tests/tools | `source/orzTest`, `illaTest`, `pictustest`, `MetadataTest`, `LoadTest`, `FilterTest`, `Stresser`, `ThumbDisplay` | Regression tests and manual/stress utilities. |
| Vendored | `source/deps/UnitTest++`, `source/3rdparty` | Test framework and third-party build configuration files. |

## Application module map

- **Startup and IPC**: `main.cpp` owns the `wxApp`, loads `Pictus V2.ini` via
  `Reg::Load`, initializes localization/codecs, creates `App::Viewer`, and
  starts `ipc_server.*`. `ipc_client.*` forwards a file argument to the running
  instance through a native hidden window and `WM_COPYDATA` (no wxNet).
- **Viewer controller**: `viewer.*` owns the frame, image cache, folder
  monitor, dialogs, input maps, status bar, zoom/pan/rotate commands, and
  window placement. Feature-specific collaborators live in
  `viewer_keyboard.cpp`, `viewer_contextmenu.*`, and `viewer_droptarget.*`.
- **Viewport**: `viewport.*` binds the render canvas, maintains zoom/pan state
  (`zoomstrategy.*`, `view_pan.*`), applies EXIF orientation, and delegates
  drawing to the render target.
- **Rendering**: `builder_viewport.cpp` and `factory_renderer.cpp` assemble
  the viewport and OpenGL backend (`hw3d_opengl_*`). `w32_*` provides the
  renderer/render-target/redraw-strategy layer. CPU-side staging uses
  `OpenGlStagingTextureSimple` to avoid the large driver PBO allocation.
- **Window composition**: `window_composition.*` implements the two
  background modes:
  - **Solid color**: normal frame with the color picker/black override.
  - **See-through**: layered top-level window with a color-keyed transparent
    background (chroma key `#FF00FF`), so the window behind shows through.
- **Theme**: `theme.*` applies dark mode by default (DWM dark title bars,
  uxtheme dark control themes, dark backgrounds/foregrounds) and can restore
  the light system palette from Settings → Interface → Dark mode.
- **Working-set trimming**: `Win::TrimWorkingSet` runs after initial show and
  after image loads/switches to return unused pages to the OS.
- **Image cache**: `imagecache.*` is the facade over background loading.
  `ic_imageloader.*` decodes headers/pixels, `ic_workerthread.*` drives
  prioritized work, and `ic_queue.*`/`ic_worklist.*`/`ic_workpackage.*` hold
  pending work. Automatic cache limit is capped at 8 MiB and the work list
  counts already-loaded packages before admitting new work.
- **Settings**: `appreg.h` defines typed settings; `registry.cpp` loads/saves
  them through `reg_*_translator.*`; `settings.*`/`settings_page.*` build the
  dialog; `dlg_*` and `cnt_color*` are individual pages/controls.
- **Viewer status formatting**: `viewer_status.*` contains pure formatting
  helpers for memory usage, load progress, resolution, and modified time.

## Image loading and rendering flow

1. `Viewer::SetImageLocation` resolves the folder, fills `Img::Cacher`, and
   starts folder monitoring.
2. `Cacher` prioritizes the current and neighboring images into a work queue;
   `DecoderWorkerThread` loads them in the background using `ImageLoader`.
3. Load notifications are posted back to `Viewer`, which activates the
   current image in `ViewPort`.
4. `ViewPort` calculates zoom/pan geometry and renders the transformed image
   or the configured background through the OpenGL render target. In
   see-through mode the clear color is the layered-window chroma key.

## Memory profile

The default automatic image-cache budget is capped at 8 MiB (instead of a
fraction of total system RAM). Decoded neighbors are deallocated when they do
not fit, only the current image is guaranteed to load, the filter threadpool
uses at most two workers, and the tiled redraw strategy allocates exact tile
coverage when the image is not pannable. Runtime dependencies no longer
include ICU, libcurl/OpenSSL, wxNet, Boost.Locale, Boost.Filesystem,
Boost.Thread, or Boost.System.

Measured with the MSYS2 UCRT64 Release build after the post-load working-set
trim:

- Idle viewer: ~1.1 MiB working set (~30 MiB before trim)
- 64x64 image: ~1.4 MiB working set
- 1920x1080 JPEG: ~1.6 MiB working set after trim (~44 MiB before trim in the
  default window; ~62 MiB with native-size auto-resize)

Committed private bytes remain higher (about 176 MiB for the 1080p case)
because the NVIDIA OpenGL driver reserves/commits large pools in-process; the
working set pages are trimmed once loading settles.

## Build

The CMake build expects a C++17 compiler, wxWidgets (core/base/gl), OpenGL/GLEW,
Boost headers, the image libraries (libjpeg, libpng, libtiff, libwebp, zlib),
and a Rust toolchain with Cargo (`rustc` targeting `x86_64-pc-windows-gnu` on
Windows). The Rust crate is built as a static library and linked into `illa`.

Example using an MSYS2 UCRT64 environment:

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build
```

The application target is `Pictus`, producing `build/bin/Pictus V2.exe` on
Windows and `build/bin/pictus-v2` on Linux. The packaged Windows build is
copied to `releases/Pictus V2.exe`; Linux packages are built with
`packaging/linux/make_deb.sh` and
`packaging/flatpak/io.github.jetarndt.PictusV2.yml`. CMake generates
localization tables from `source/Pictus/Res/lang.json` during the build. See
[`PLATFORM_SUPPORT.md`](PLATFORM_SUPPORT.md) for the Linux preview status and
macOS port plan.

## Line count

Counts include `.cpp`, `.h`, `.hpp`, `.c`, `.cc`, `.rc`, `.rc2`, `.py`, and
`.iss` files tracked in the working tree; `build/` and generated localization
files are excluded. "Non-blank" excludes whitespace-only lines.

| Area | Files | Lines | Non-blank |
|---|---:|---:|---:|
| Pictus app (`source/Pictus`) | 174 | 11,981 | 9,830 |
| illa imaging library (`source/deps/illa`) | 175 | 10,646 | 8,751 |
| Rust crate (`rust/pictus_core`) | 1 | 1,099 | 1,010 |
| orz foundation library (`source/deps/orz`) | 62 | 3,415 | 2,754 |
| Metadata library (`source/deps/Metadata`) | 15 | 918 | 788 |
| PictThumbs provider (`source/PictThumbs`) | 18 | 953 | 793 |
| Tests and tools | 61 | 3,911 | 3,260 |
| **Project subtotal (excl. vendored)** | **506** | **32,923** | **27,186** |
| UnitTest++ (vendored) | 64 | 4,839 | 3,831 |
| 3rdparty configs/scripts (vendored) | 15 | 4,172 | 3,419 |
| **All source-like files** | **585** | **41,934** | **34,436** |

Production application/library/provider code alone (excluding tests/tools and
vendored files): **445 files, 29,012 lines (23,926 non-blank)**.
CMake build files add another 14 files / ~390 lines.
