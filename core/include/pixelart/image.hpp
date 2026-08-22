#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace pixelart {

struct Color {
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
  uint8_t a = 255;

  bool operator==(const Color& other) const noexcept {
    return r == other.r && g == other.g && b == other.b && a == other.a;
  }
};
static_assert(sizeof(Color) == 4, "Color must be tightly packed RGBA8");

// Row-major RGBA8 image buffer, independent of any windowing/graphics library.
class Image {
 public:
  Image() = default;
  Image(int width, int height);

  int Width() const noexcept { return width_; }
  int Height() const noexcept { return height_; }

  Color& At(int x, int y);
  const Color& At(int x, int y) const;

  const uint8_t* Data() const noexcept;
  uint8_t* MutableData() noexcept;
  size_t SizeBytes() const noexcept;

 private:
  int width_ = 0;
  int height_ = 0;
  std::vector<Color> pixels_;
};

}  // namespace pixelart
