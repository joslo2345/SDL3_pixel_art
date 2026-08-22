#include <doctest/doctest.h>

#include <cmath>
#include <vector>

#include "pixelart/dither.hpp"
#include "pixelart/palette.hpp"

using pixelart::Color;
using pixelart::DitherMode;
using pixelart::Image;

namespace {

Image MakeHorizontalGradient(int width, int height) {
  Image img(width, height);
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const uint8_t v = static_cast<uint8_t>((x * 255) / (width - 1));
      img.At(x, y) = Color{v, v, v, 255};
    }
  }
  return img;
}

bool ImagesEqual(const Image& a, const Image& b) {
  if (a.Width() != b.Width() || a.Height() != b.Height()) return false;
  for (int y = 0; y < a.Height(); ++y) {
    for (int x = 0; x < a.Width(); ++x) {
      if (!(a.At(x, y) == b.At(x, y))) return false;
    }
  }
  return true;
}

}  // namespace

TEST_CASE("QuantizeWithDither Bayer4x4 is deterministic") {
  Image src = MakeHorizontalGradient(16, 16);
  std::vector<Color> palette = pixelart::MedianCutPalette(src, 4);

  Image out1 = pixelart::QuantizeWithDither(src, palette, DitherMode::Bayer4x4);
  Image out2 = pixelart::QuantizeWithDither(src, palette, DitherMode::Bayer4x4);

  CHECK(ImagesEqual(out1, out2));
}

TEST_CASE("Dither modes visibly differ from flat (None) quantization at low K") {
  Image src = MakeHorizontalGradient(32, 32);
  std::vector<Color> palette = pixelart::MedianCutPalette(src, 4);

  Image none = pixelart::QuantizeWithDither(src, palette, DitherMode::None);
  Image bayer4 = pixelart::QuantizeWithDither(src, palette, DitherMode::Bayer4x4);
  Image bayer8 = pixelart::QuantizeWithDither(src, palette, DitherMode::Bayer8x8);
  Image fs = pixelart::QuantizeWithDither(src, palette, DitherMode::FloydSteinberg);

  CHECK_FALSE(ImagesEqual(none, bayer4));
  CHECK_FALSE(ImagesEqual(none, bayer8));
  CHECK_FALSE(ImagesEqual(none, fs));
  CHECK_FALSE(ImagesEqual(bayer4, fs));
}

TEST_CASE("Floyd-Steinberg conserves average tone within a small tolerance") {
  // A large-enough gradient so boundary error clipping (error diffused past
  // the image edges is dropped) stays a small fraction of the total.
  const int w = 64, h = 64;
  Image src = MakeHorizontalGradient(w, h);
  std::vector<Color> palette = {Color{0, 0, 0, 255}, Color{255, 255, 255, 255}};

  Image out = pixelart::QuantizeWithDither(src, palette, DitherMode::FloydSteinberg);

  double sumOriginal = 0, sumQuantized = 0;
  for (int y = 0; y < h; ++y) {
    for (int x = 0; x < w; ++x) {
      sumOriginal += src.At(x, y).r;
      sumQuantized += out.At(x, y).r;
    }
  }
  const double meanOriginal = sumOriginal / (w * h);
  const double meanQuantized = sumQuantized / (w * h);

  CHECK(std::abs(meanOriginal - meanQuantized) < 5.0);
}
