#include "pixelart/pipeline.hpp"

#include "pixelart/downsample.hpp"
#include "pixelart/palette.hpp"
#include "pixelart/upscale.hpp"

namespace pixelart {

PipelineResult RunPipeline(const Image& source, const PipelineParams& params) {
  PipelineResult result;

  Image blocks = BlockAverageDownsample(source, params.blockSize);
  result.palette = MedianCutPalette(blocks, params.paletteSize);
  result.lowRes = QuantizeWithDither(blocks, result.palette, params.dither);
  result.display = NearestUpscale(result.lowRes, source.Width(), source.Height());

  return result;
}

}  // namespace pixelart
