#include "texture_view.hpp"

namespace pixelart_app {

TextureView::~TextureView() {
  if (texture_) {
    SDL_DestroyTexture(texture_);
  }
}

void TextureView::Update(SDL_Renderer* renderer, const pixelart::Image& image) {
  if (image.Width() <= 0 || image.Height() <= 0) {
    return;
  }

  if (!texture_ || width_ != image.Width() || height_ != image.Height()) {
    if (texture_) {
      SDL_DestroyTexture(texture_);
      texture_ = nullptr;
    }
    texture_ = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, image.Width(),
                                  image.Height());
    if (!texture_) {
      SDL_Log("TextureView: SDL_CreateTexture failed: %s", SDL_GetError());
      width_ = height_ = 0;
      return;
    }
    SDL_SetTextureScaleMode(texture_, SDL_SCALEMODE_NEAREST);
    width_ = image.Width();
    height_ = image.Height();
  }

  SDL_UpdateTexture(texture_, nullptr, image.Data(), image.Width() * 4);
}

}  // namespace pixelart_app
