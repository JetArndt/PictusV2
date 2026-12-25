<p align="center">
  <img src="assets/logo.png" alt="Pictus V2 logo" width="150">
</p>

# Pictus V2

<p align="center">
  <a href="releases/Pictus%20V2.exe">
    <img src="https://img.shields.io/badge/Download-Pictus%20V2%20for%20Windows-2ea44f?style=for-the-badge&logo=windows" alt="Download Pictus V2 for Windows">
  </a>
  <a href="releases/pictus-v2_1.7.0_amd64.deb">
    <img src="https://img.shields.io/badge/Download-.deb%20for%20Linux-E95420?style=for-the-badge&logo=debian" alt="Download Pictus V2 .deb for Linux">
  </a>
  <a href="releases/pictus-v2_1.7.0_x86_64.flatpak">
    <img src="https://img.shields.io/badge/Download-Flatpak%20for%20Linux-4A90E2?style=for-the-badge&logo=flatpak&logoColor=white" alt="Download Pictus V2 Flatpak for Linux">
  </a>
</p>

Pictus V2 is a **continued fork** of [Pictus](https://github.com/poppeman/Pictus) by Pontus Mårdnäs.
The original project is no longer developed; this fork focuses on modern cleanups, lower memory
usage, a dark UI by default, see-through background mode, and selectively porting low-level
image code to Rust.

Pictus V2 is a free image viewer. It is designed to be fast and simple to use while avoiding to waste precious screen space.

## Preview

![Pictus V2 showing the logo in the dark-themed viewer](assets/preview.png)

## Install Pictus V2

### Ready-to-run build

A compiled Windows x64 build is included in the [`releases`](releases) folder:

1. Click the **Download Pictus V2 for Windows** button above, or download **[`releases/Pictus V2.exe`](releases/Pictus%20V2.exe)** directly.
2. Put it in any folder you like and run it. No installer or extra DLLs are required.
3. On first launch Windows may show a SmartScreen prompt for an unsigned build; choose **More info → Run anyway** if you trust the download.

### Linux preview (.deb / Flatpak)

Experimental x86_64 Linux packages are available in two formats:

**Debian/Ubuntu `.deb`** — **[`releases/pictus-v2_1.7.0_amd64.deb`](releases/pictus-v2_1.7.0_amd64.deb)**

```sh
sudo apt install ./pictus-v2_1.7.0_amd64.deb
pictus-v2
```

**Flatpak bundle** — **[`releases/pictus-v2_1.7.0_x86_64.flatpak`](releases/pictus-v2_1.7.0_x86_64.flatpak)**

```sh
flatpak install --user ./pictus-v2_1.7.0_x86_64.flatpak
flatpak run io.github.jetarndt.PictusV2
```

The Flatpak uses the `org.gnome.Platform//50` runtime from Flathub (the bundle points to the Flathub runtime repository for automatic runtime installation). Both packages were built and smoke-tested on Debian 13 x86_64 in a VirtualBox VM.
See [PLATFORM_SUPPORT.md](PLATFORM_SUPPORT.md) for current Linux limitations and the macOS plan.

### Platform support

| Platform | Status |
|---|---|
| Windows 10/11 (x64) | **Supported** — standalone build in [`releases/Pictus V2.exe`](releases/Pictus%20V2.exe) |
| Linux (x64) | **Experimental preview** — `.deb` and `.flatpak` in [`releases/`](releases), tested on Debian 13 x86_64 |
| Linux (arm64) | Planned — see the [Linux and macOS support plan](PLATFORM_SUPPORT.md) |
| macOS (Intel / Apple silicon) | Planned — see the [Linux and macOS support plan](PLATFORM_SUPPORT.md) |

### Build from source

Pictus V2 builds with CMake, a C++17 compiler (MSYS2 UCRT64 recommended), wxWidgets, OpenGL/GLEW, Boost headers, the image libraries (libjpeg, libpng, libtiff, libwebp, zlib), and Rust/Cargo.

```sh
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build
```

The executable is written to `build/bin/Pictus V2.exe`.

### Settings highlights

- **Dark mode** is enabled by default (Settings → Interface → Dark mode).
- **Background color** supports a solid color with the full color picker, plus a **See-through** mode.
- Automatic image-cache memory is capped at 8 MiB and the working set is trimmed after loading.
