# SDL3 Pixel Art Converter

A desktop app that turns any image into pixel art in real time. Load a PNG or
JPG, tune block size / palette size / dithering with sliders, and export the
result — all with instant visual feedback.

Built in C++20 with SDL3 and Dear ImGui.

## Features

- **Block-average downsampling** — divides the image into `blockSize x
  blockSize` blocks and averages each one down to a single pixel.
- **Deterministic palette generation** — recursive median-cut color
  quantization; the same image and palette size always produce the same
  palette.
- **Dithering** — None, Bayer 4x4, Bayer 8x8, or Floyd-Steinberg, applied
  during quantization to the generated palette.
- **Nearest-neighbor upscale** — the low-res, quantized image is scaled back
  up to the source resolution for crisp pixel-art blocks on screen.
- **Live preview** — parameter changes are debounced and recomputed
  automatically; original and pixelated views are shown side by side.
- **Native Open/Save dialogs** via `nativefiledialog-extended`.

## Pipeline

```
source image
    -> BlockAverageDownsample (blockSize)
    -> MedianCutPalette (paletteSize)
    -> QuantizeWithDither (palette, ditherMode)
    -> NearestUpscale (back to source resolution, for display)
```

The pipeline lives in `core/` as a small, dependency-free library
(`core/include/pixelart/`, `core/src/`) with its own unit tests, independent
of the SDL/ImGui application shell in `app/`.

## Building

```sh
cmake -S . -B build -G Ninja
cmake --build build
./build/app/pixelart_app        # macOS/Linux
build\app\pixelart_app.exe      # Windows
```

All dependencies (SDL3, SDL3_image, Dear ImGui, nativefiledialog-extended) are
fetched and built from source via CMake `FetchContent` — no system packages to
install beyond a C++20 compiler, CMake, and Ninja.

See [`docs/BUILDING.md`](docs/BUILDING.md) for platform-specific
prerequisites, the Linux runtime note on `xdg-desktop-portal`, and notes for
contributors.

## Testing

```sh
ctest --test-dir build --output-on-failure
```

Unit tests in `tests/` cover downsampling, palette generation, and dithering.

## Project layout

```
core/    pipeline library: image, downsample, palette, dither, upscale
app/     SDL3 + Dear ImGui application (window, UI panel, texture display)
tests/   unit tests for core/
cmake/   helper CMake modules (Dear ImGui target definition)
docs/    build documentation
```

## License

MIT — see [LICENSE](LICENSE).
