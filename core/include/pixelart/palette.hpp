#pragma once

#include <vector>

#include "pixelart/image.hpp"

namespace pixelart {

// Deterministic recursive median-cut palette generation: repeatedly splits the
// box with the largest range on its widest RGB channel at the median, until k
// boxes exist (or no box can be split further), then outputs each box's
// average color. Same input + k always reproduces the same palette.
std::vector<Color> MedianCutPalette(const Image& lowRes, int k);

}  // namespace pixelart
