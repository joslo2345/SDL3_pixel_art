#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>

#include "pixelart/downsample.hpp"

using pixelart::Color;
using pixelart::Image;

TEST_CASE("BlockAverageDownsample averages full 2x2 blocks") {
  // 4x4 image, two vertical stripes of value 10/30 (left block) and 50/70 (right block),
  // repeated on rows 2-3, so both output rows should be identical.
  Image src(4, 4);
  for (int y = 0; y < 4; ++y) {
    src.At(0, y) = Color{10, 10, 10, 255};
    src.At(1, y) = Color{30, 30, 30, 255};
    src.At(2, y) = Color{50, 50, 50, 255};
    src.At(3, y) = Color{70, 70, 70, 255};
  }

  Image out = pixelart::BlockAverageDownsample(src, 2);

  REQUIRE(out.Width() == 2);
  REQUIRE(out.Height() == 2);

  CHECK(out.At(0, 0) == Color{20, 20, 20, 255});
  CHECK(out.At(1, 0) == Color{60, 60, 60, 255});
  CHECK(out.At(0, 1) == Color{20, 20, 20, 255});
  CHECK(out.At(1, 1) == Color{60, 60, 60, 255});
}

TEST_CASE("BlockAverageDownsample handles partial edge blocks") {
  // 3x1 image, blockSize 2: first block covers x=0,1 (full), second covers x=2 only (partial).
  Image src(3, 1);
  src.At(0, 0) = Color{10, 0, 0, 255};
  src.At(1, 0) = Color{30, 0, 0, 255};
  src.At(2, 0) = Color{90, 0, 0, 255};

  Image out = pixelart::BlockAverageDownsample(src, 2);

  REQUIRE(out.Width() == 2);
  REQUIRE(out.Height() == 1);

  CHECK(out.At(0, 0) == Color{20, 0, 0, 255});
  CHECK(out.At(1, 0) == Color{90, 0, 0, 255});
}

TEST_CASE("BlockAverageDownsample with blockSize 1 is identity") {
  Image src(2, 2);
  src.At(0, 0) = Color{1, 2, 3, 255};
  src.At(1, 0) = Color{4, 5, 6, 255};
  src.At(0, 1) = Color{7, 8, 9, 255};
  src.At(1, 1) = Color{10, 11, 12, 255};

  Image out = pixelart::BlockAverageDownsample(src, 1);

  REQUIRE(out.Width() == 2);
  REQUIRE(out.Height() == 2);
  CHECK(out.At(0, 0) == src.At(0, 0));
  CHECK(out.At(1, 0) == src.At(1, 0));
  CHECK(out.At(0, 1) == src.At(0, 1));
  CHECK(out.At(1, 1) == src.At(1, 1));
}
