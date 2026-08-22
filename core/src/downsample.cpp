#include "pixelart/downsample.hpp"

#include <algorithm>
#include <cstdint>

namespace pixelart {

Image BlockAverageDownsample(const Image& src, int blockSize) {
  const int srcW = src.Width();
  const int srcH = src.Height();
  const int dstW = (srcW + blockSize - 1) / blockSize;
  const int dstH = (srcH + blockSize - 1) / blockSize;

  Image dst(dstW, dstH);

  for (int by = 0; by < dstH; ++by) {
    const int y0 = by * blockSize;
    const int y1 = std::min(y0 + blockSize, srcH);
    for (int bx = 0; bx < dstW; ++bx) {
      const int x0 = bx * blockSize;
      const int x1 = std::min(x0 + blockSize, srcW);

      uint64_t sumR = 0, sumG = 0, sumB = 0, sumA = 0;
      const int count = (x1 - x0) * (y1 - y0);
      for (int y = y0; y < y1; ++y) {
        for (int x = x0; x < x1; ++x) {
          const Color& c = src.At(x, y);
          sumR += c.r;
          sumG += c.g;
          sumB += c.b;
          sumA += c.a;
        }
      }

      dst.At(bx, by) = Color{
          static_cast<uint8_t>(sumR / count),
          static_cast<uint8_t>(sumG / count),
          static_cast<uint8_t>(sumB / count),
          static_cast<uint8_t>(sumA / count),
      };
    }
  }

  return dst;
}

}  // namespace pixelart
