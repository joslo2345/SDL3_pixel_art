#include "pixelart/image.hpp"

namespace pixelart {

Image::Image(int width, int height)
    : width_(width), height_(height), pixels_(static_cast<size_t>(width) * height) {}

Color& Image::At(int x, int y) { return pixels_[static_cast<size_t>(y) * width_ + x]; }

const Color& Image::At(int x, int y) const { return pixels_[static_cast<size_t>(y) * width_ + x]; }

const uint8_t* Image::Data() const noexcept { return reinterpret_cast<const uint8_t*>(pixels_.data()); }

uint8_t* Image::MutableData() noexcept { return reinterpret_cast<uint8_t*>(pixels_.data()); }

size_t Image::SizeBytes() const noexcept { return pixels_.size() * sizeof(Color); }

}  // namespace pixelart
