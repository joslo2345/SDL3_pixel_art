#pragma once

#include <vector>

#include "pixelart/dither.hpp"
#include "pixelart/image.hpp"

namespace pixelart {

struct PipelineParams {
  int blockSize = 8;
  int paletteSize = 16;
  DitherMode dither = DitherMode::None;
};

struct PipelineResult {
  Image lowRes;               // downsampled + quantized, small
  Image display;               // nearest-neighbor upscaled back to source size
  std::vector<Color> palette;  // for an optional palette-swatch UI
};

PipelineResult RunPipeline(const Image& source, const PipelineParams& params);

}  // namespace pixelart
