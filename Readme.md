<p align="center">
  <img src="assets/logo.png" alt="Pictus V2 logo" width="460">
</p>

# Pictus V2

Pictus V2 is a **continued fork** of [Pictus](https://github.com/poppeman/Pictus) by Pontus Mårdnäs.
The original project is no longer developed; this fork focuses on modern cleanups, lower memory
usage, a dark UI by default, see-through background mode, and selectively porting low-level
image code to Rust.

Pictus V2 is a free image viewer. It is designed to be fast and simple to use while avoiding to waste precious screen space.

## Preview

![Pictus V2 showing the logo in the dark-themed viewer](assets/preview.png)

## Install Pictus V2

### Ready-to-run build

A compiled Windows build is included at the repository root:

1. Download **[`Pictus V2.exe`](Pictus%20V2.exe)** from this repository.
2. Put it in any folder you like and run it. No installer or extra DLLs are required.
3. On first launch Windows may show a SmartScreen prompt for an unsigned build; choose **More info → Run anyway** if you trust the download.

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
