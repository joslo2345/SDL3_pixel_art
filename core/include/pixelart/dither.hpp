#pragma once

#include <vector>

#include "pixelart/image.hpp"

namespace pixelart {

enum class DitherMode { None, Bayer4x4, Bayer8x8, FloydSteinberg };

// Maps each pixel of lowRes to the nearest color in palette (squared RGB
// distance), applying dithering per mode. Alpha is copied through unchanged.
// If palette is empty, returns lowRes unchanged.
Image QuantizeWithDither(const Image& lowRes, const std::vector<Color>& palette, DitherMode mode);

}  // namespace pixelart
