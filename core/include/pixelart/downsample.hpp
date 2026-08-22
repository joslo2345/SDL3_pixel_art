#pragma once

#include "pixelart/image.hpp"

namespace pixelart {

// Divides src into blockSize x blockSize blocks (partial blocks at the
// right/bottom edges average only the pixels that exist) and returns one
// averaged pixel per block. Output size is ceil(W/blockSize) x ceil(H/blockSize).
Image BlockAverageDownsample(const Image& src, int blockSize);

}  // namespace pixelart
