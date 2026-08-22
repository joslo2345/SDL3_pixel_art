#pragma once

#include <SDL3/SDL.h>

#include "pixelart/image.hpp"

namespace pixelart_app {

// Converts an SDL_Surface (any pixel format) into a pixelart::Image (RGBA8).
// Returns an empty Image (0x0) on failure; check the result's Width()/Height().
pixelart::Image SurfaceFromSDL(SDL_Surface* surface);

// Wraps a pixelart::Image's pixel data as an SDL_Surface (SDL_PIXELFORMAT_RGBA32).
// The returned surface does not own the image's memory; the Image must outlive it.
SDL_Surface* SurfaceViewOf(pixelart::Image& image);

}  // namespace pixelart_app
