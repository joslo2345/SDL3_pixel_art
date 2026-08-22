#include "pixelart/dither.hpp"

#include <algorithm>
#include <climits>
#include <cmath>

namespace pixelart {

namespace {

uint8_t ClampToByte(int v) { return static_cast<uint8_t>(std::clamp(v, 0, 255)); }

Color NearestPaletteColor(const Color& c, const std::vector<Color>& palette) {
  size_t bestIdx = 0;
  int bestDist = INT_MAX;
  for (size_t i = 0; i < palette.size(); ++i) {
    const int dr = static_cast<int>(c.r) - palette[i].r;
    const int dg = static_cast<int>(c.g) - palette[i].g;
    const int db = static_cast<int>(c.b) - palette[i].b;
    const int dist = dr * dr + dg * dg + db * db;
    if (dist < bestDist) {
      bestDist = dist;
      bestIdx = i;
    }
  }
  return Color{palette[bestIdx].r, palette[bestIdx].g, palette[bestIdx].b, c.a};
}

Image QuantizeFlat(const Image& lowRes, const std::vector<Color>& palette) {
  Image out(lowRes.Width(), lowRes.Height());
  for (int y = 0; y < lowRes.Height(); ++y) {
    for (int x = 0; x < lowRes.Width(); ++x) {
      out.At(x, y) = NearestPaletteColor(lowRes.At(x, y), palette);
    }
  }
  return out;
}

// clang-format off
constexpr int kBayer4x4[4][4] = {
    { 0,  8,  2, 10},
    {12,  4, 14,  6},
    { 3, 11,  1,  9},
    {15,  7, 13,  5},
};

constexpr int kBayer8x8[8][8] = {
    { 0, 48, 12, 60,  3, 51, 15, 63},
    {32, 16, 44, 28, 35, 19, 47, 31},
    { 8, 56,  4, 52, 11, 59,  7, 55},
    {40, 24, 36, 20, 43, 27, 39, 23},
    { 2, 50, 14, 62,  1, 49, 13, 61},
    {34, 18, 46, 30, 33, 17, 45, 29},
    {10, 58,  6, 54,  9, 57,  5, 53},
    {42, 26, 38, 22, 41, 25, 37, 21},
};
// clang-format on

// Biases each pixel by a per-pixel threshold from the Bayer matrix (scaled to
// roughly one palette "step") before doing the nearest-color search, so the
// quantization boundary itself gets a repeating ordered-noise pattern.
Image QuantizeBayer(const Image& lowRes, const std::vector<Color>& palette, int matrixSize, const int* matrixData) {
  const double amplitude = 255.0 / std::max(2.0, std::cbrt(static_cast<double>(palette.size())));
  const double cells = static_cast<double>(matrixSize) * matrixSize;

  Image out(lowRes.Width(), lowRes.Height());
  for (int y = 0; y < lowRes.Height(); ++y) {
    for (int x = 0; x < lowRes.Width(); ++x) {
      const int mv = matrixData[(y % matrixSize) * matrixSize + (x % matrixSize)];
      const double normalized = (mv + 0.5) / cells - 0.5;  // spans (-0.5, 0.5)
      const double bias = normalized * amplitude;

      const Color& c = lowRes.At(x, y);
      const Color biased{
          ClampToByte(static_cast<int>(std::lround(c.r + bias))),
          ClampToByte(static_cast<int>(std::lround(c.g + bias))),
          ClampToByte(static_cast<int>(std::lround(c.b + bias))),
          c.a,
      };
      const Color nearest = NearestPaletteColor(biased, palette);
      out.At(x, y) = Color{nearest.r, nearest.g, nearest.b, c.a};
    }
  }
  return out;
}

// Sequential (non-serpentine) Floyd-Steinberg error diffusion: the
// quantization error at each pixel is distributed to not-yet-visited
// neighbors (7/16 right, 3/16 below-left, 5/16 below, 1/16 below-right).
// Error diffused past the image edges is simply dropped.
Image QuantizeFloydSteinberg(const Image& lowRes, const std::vector<Color>& palette) {
  const int w = lowRes.Width();
  const int h = lowRes.Height();
  Image out(w, h);

  std::vector<double> bufR(static_cast<size_t>(w) * h);
  std::vector<double> bufG(static_cast<size_t>(w) * h);
  std::vector<double> bufB(static_cast<size_t>(w) * h);
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      const Color& c = lowRes.At(x, y);
      const size_t idx = static_cast<size_t>(y) * w + x;
      bufR[idx] = c.r;
      bufG[idx] = c.g;
      bufB[idx] = c.b;
    }
  }

  auto at = [w](std::vector<double>& buf, int x, int y) -> double& { return buf[static_cast<size_t>(y) * w + x]; };

  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      const double r = at(bufR, x, y);
      const double g = at(bufG, x, y);
      const double b = at(bufB, x, y);

      const Color sample{ClampToByte(static_cast<int>(std::lround(r))), ClampToByte(static_cast<int>(std::lround(g))),
                          ClampToByte(static_cast<int>(std::lround(b))), 255};
      const Color nearest = NearestPaletteColor(sample, palette);
      out.At(x, y) = Color{nearest.r, nearest.g, nearest.b, lowRes.At(x, y).a};

      const double errR = r - nearest.r;
      const double errG = g - nearest.g;
      const double errB = b - nearest.b;

      if (x + 1 < w) {
        at(bufR, x + 1, y) += errR * 7.0 / 16.0;
        at(bufG, x + 1, y) += errG * 7.0 / 16.0;
        at(bufB, x + 1, y) += errB * 7.0 / 16.0;
      }
      if (y + 1 < h) {
        if (x - 1 >= 0) {
          at(bufR, x - 1, y + 1) += errR * 3.0 / 16.0;
          at(bufG, x - 1, y + 1) += errG * 3.0 / 16.0;
          at(bufB, x - 1, y + 1) += errB * 3.0 / 16.0;
        }
        at(bufR, x, y + 1) += errR * 5.0 / 16.0;
        at(bufG, x, y + 1) += errG * 5.0 / 16.0;
        at(bufB, x, y + 1) += errB * 5.0 / 16.0;
        if (x + 1 < w) {
          at(bufR, x + 1, y + 1) += errR * 1.0 / 16.0;
          at(bufG, x + 1, y + 1) += errG * 1.0 / 16.0;
          at(bufB, x + 1, y + 1) += errB * 1.0 / 16.0;
        }
      }
    }
  }

  return out;
}

}  // namespace

Image QuantizeWithDither(const Image& lowRes, const std::vector<Color>& palette, DitherMode mode) {
  if (palette.empty()) {
    return lowRes;
  }

  switch (mode) {
    case DitherMode::Bayer4x4:
      return QuantizeBayer(lowRes, palette, 4, &kBayer4x4[0][0]);
    case DitherMode::Bayer8x8:
      return QuantizeBayer(lowRes, palette, 8, &kBayer8x8[0][0]);
    case DitherMode::FloydSteinberg:
      return QuantizeFloydSteinberg(lowRes, palette);
    case DitherMode::None:
    default:
      return QuantizeFlat(lowRes, palette);
  }
}

}  // namespace pixelart
