#pragma once

#include <SDL3/SDL.h>

#include <string>

#include "pixelart/image.hpp"
#include "pixelart/pipeline.hpp"
#include "texture_view.hpp"

namespace pixelart_app {

class App {
 public:
  bool Init();
  void Run();
  void Shutdown();

 private:
  void LoadSourceImage(const std::string& path);
  void RecomputePixelated();
  void OpenImageDialog();
  void SaveResultDialog();

  SDL_Window* window_ = nullptr;
  SDL_Renderer* renderer_ = nullptr;

  pixelart::Image sourceImage_;
  pixelart::PipelineParams params_;
  bool dirty_ = false;
  Uint64 lastEditTicks_ = 0;
  static constexpr Uint64 kDebounceMs = 120;

  TextureView originalTexture_;
  TextureView pixelatedTexture_;
  pixelart::Image lastPixelatedImage_;
};

}  // namespace pixelart_app
