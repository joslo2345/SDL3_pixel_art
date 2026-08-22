#pragma once

#include "pixelart/image.hpp"

namespace pixelart {

// Nearest-neighbor scales src up (or down) to targetWidth x targetHeight.
Image NearestUpscale(const Image& src, int targetWidth, int targetHeight);

}  // namespace pixelart
