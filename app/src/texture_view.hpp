#pragma once

#include <SDL3/SDL.h>

#include "pixelart/image.hpp"

namespace pixelart_app {

// RAII wrapper around a streaming SDL_Texture kept in sync with a pixelart::Image.
// Recreates the underlying texture only when the image dimensions change.
class TextureView {
 public:
  TextureView() = default;
  ~TextureView();

  TextureView(const TextureView&) = delete;
  TextureView& operator=(const TextureView&) = delete;

  void Update(SDL_Renderer* renderer, const pixelart::Image& image);

  SDL_Texture* Texture() const noexcept { return texture_; }
  int Width() const noexcept { return width_; }
  int Height() const noexcept { return height_; }

 private:
  SDL_Texture* texture_ = nullptr;
  int width_ = 0;
  int height_ = 0;
};

}  // namespace pixelart_app
