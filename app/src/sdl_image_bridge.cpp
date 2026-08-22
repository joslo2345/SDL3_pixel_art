#include "sdl_image_bridge.hpp"

#include <cstring>

namespace pixelart_app {

pixelart::Image SurfaceFromSDL(SDL_Surface* surface) {
  if (!surface) {
    return pixelart::Image();
  }

  SDL_Surface* rgba = surface;
  bool ownsRgba = false;
  if (surface->format != SDL_PIXELFORMAT_RGBA32) {
    rgba = SDL_ConvertSurface(surface, SDL_PIXELFORMAT_RGBA32);
    if (!rgba) {
      SDL_Log("SurfaceFromSDL: SDL_ConvertSurface failed: %s", SDL_GetError());
      return pixelart::Image();
    }
    ownsRgba = true;
  }

  pixelart::Image image(rgba->w, rgba->h);
  const auto* src = static_cast<const uint8_t*>(rgba->pixels);
  uint8_t* dst = image.MutableData();
  const size_t rowBytes = static_cast<size_t>(rgba->w) * 4;
  for (int y = 0; y < rgba->h; ++y) {
    std::memcpy(dst + y * rowBytes, src + y * rgba->pitch, rowBytes);
  }

  if (ownsRgba) {
    SDL_DestroySurface(rgba);
  }
  return image;
}

SDL_Surface* SurfaceViewOf(pixelart::Image& image) {
  return SDL_CreateSurfaceFrom(image.Width(), image.Height(), SDL_PIXELFORMAT_RGBA32, image.MutableData(),
                                image.Width() * 4);
}

}  // namespace pixelart_app
