#include "pixelart/upscale.hpp"

namespace pixelart {

Image NearestUpscale(const Image& src, int targetWidth, int targetHeight) {
  Image dst(targetWidth, targetHeight);

  const int srcW = src.Width();
  const int srcH = src.Height();

  for (int y = 0; y < targetHeight; ++y) {
    const int srcY = (y * srcH) / targetHeight;
    for (int x = 0; x < targetWidth; ++x) {
      const int srcX = (x * srcW) / targetWidth;
      dst.At(x, y) = src.At(srcX, srcY);
    }
  }

  return dst;
}

}  // namespace pixelart
