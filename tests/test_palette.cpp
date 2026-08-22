#include <doctest/doctest.h>

#include <algorithm>
#include <vector>

#include "pixelart/palette.hpp"

using pixelart::Color;
using pixelart::Image;

namespace {
bool ContainsColor(const std::vector<Color>& colors, const Color& c) {
  return std::find(colors.begin(), colors.end(), c) != colors.end();
}
}  // namespace

TEST_CASE("MedianCutPalette recovers exactly 3 known distinct colors at K=3") {
  // Exactly one pixel per color, pixel count == K: whichever channel/order the
  // splits happen in, the algorithm must keep splitting (every 2+ pixel box
  // still has nonzero range) until all 3 boxes are singletons, so the result
  // is guaranteed to be exactly these 3 colors regardless of tie-breaking.
  Image src(3, 1);
  const Color red{200, 20, 20, 255};
  const Color green{20, 200, 20, 255};
  const Color blue{20, 20, 200, 255};

  src.At(0, 0) = red;
  src.At(1, 0) = green;
  src.At(2, 0) = blue;

  std::vector<Color> palette = pixelart::MedianCutPalette(src, 3);

  REQUIRE(palette.size() == 3);
  CHECK(ContainsColor(palette, red));
  CHECK(ContainsColor(palette, green));
  CHECK(ContainsColor(palette, blue));
}

TEST_CASE("MedianCutPalette at K=1 returns the overall average color") {
  Image src(2, 1);
  src.At(0, 0) = Color{0, 0, 0, 255};
  src.At(1, 0) = Color{100, 100, 100, 255};

  std::vector<Color> palette = pixelart::MedianCutPalette(src, 1);

  REQUIRE(palette.size() == 1);
  CHECK(palette[0] == Color{50, 50, 50, 255});
}

TEST_CASE("MedianCutPalette stops early when fewer distinct colors than K exist") {
  // Every pixel identical: only one distinct color no matter how large K is.
  Image src(4, 4);
  for (int y = 0; y < 4; ++y) {
    for (int x = 0; x < 4; ++x) {
      src.At(x, y) = Color{42, 42, 42, 255};
    }
  }

  std::vector<Color> palette = pixelart::MedianCutPalette(src, 16);

  REQUIRE(palette.size() == 1);
  CHECK(palette[0] == Color{42, 42, 42, 255});
}
