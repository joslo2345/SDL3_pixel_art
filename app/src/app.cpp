#include "app.hpp"

#include <SDL3_image/SDL_image.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>
#include <nfd.h>

#include <filesystem>

#include "sdl_image_bridge.hpp"
#include "ui_panel.hpp"

namespace pixelart_app {

bool App::Init() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return false;
  }

  window_ = SDL_CreateWindow("SDL3 Pixel Art", 1280, 800, SDL_WINDOW_RESIZABLE);
  if (!window_) {
    SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
    return false;
  }

  renderer_ = SDL_CreateRenderer(window_, nullptr);
  if (!renderer_) {
    SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
    return false;
  }
  SDL_SetRenderVSync(renderer_, 1);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO& io = ImGui::GetIO();
  io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
  ImGui::StyleColorsDark();

  if (!ImGui_ImplSDL3_InitForSDLRenderer(window_, renderer_)) {
    SDL_Log("ImGui_ImplSDL3_InitForSDLRenderer failed");
    return false;
  }
  if (!ImGui_ImplSDLRenderer3_Init(renderer_)) {
    SDL_Log("ImGui_ImplSDLRenderer3_Init failed");
    return false;
  }

  if (NFD_Init() != NFD_OKAY) {
    SDL_Log("NFD_Init failed: %s", NFD_GetError());
    return false;
  }

  LoadSourceImage((std::filesystem::path(PIXELART_TEST_IMAGE_DIR) / "gradient.png").string());

  return true;
}

void App::LoadSourceImage(const std::string& path) {
  SDL_Surface* surface = IMG_Load(path.c_str());
  if (!surface) {
    SDL_Log("IMG_Load failed for '%s': %s", path.c_str(), SDL_GetError());
    return;
  }

  sourceImage_ = SurfaceFromSDL(surface);
  originalTexture_.Update(renderer_, sourceImage_);
  SDL_DestroySurface(surface);

  dirty_ = true;
  lastEditTicks_ = SDL_GetTicks();
}

void App::RecomputePixelated() {
  if (sourceImage_.Width() <= 0 || sourceImage_.Height() <= 0) {
    return;
  }
  pixelart::PipelineResult result = pixelart::RunPipeline(sourceImage_, params_);
  pixelatedTexture_.Update(renderer_, result.display);
  lastPixelatedImage_ = result.display;
}

void App::OpenImageDialog() {
  const nfdu8filteritem_t filters[] = {{"Images", "png,jpg,jpeg"}};
  char* path = nullptr;
  const nfdresult_t result = NFD_OpenDialogU8(&path, filters, 1, nullptr);
  if (result == NFD_OKAY) {
    LoadSourceImage(path);
    NFD_FreePathU8(path);
  } else if (result == NFD_ERROR) {
    SDL_Log("NFD_OpenDialogU8 failed: %s", NFD_GetError());
  }
}

void App::SaveResultDialog() {
  if (lastPixelatedImage_.Width() <= 0 || lastPixelatedImage_.Height() <= 0) {
    SDL_Log("SaveResultDialog: nothing to save yet");
    return;
  }

  const nfdu8filteritem_t filters[] = {{"PNG Image", "png"}};
  char* path = nullptr;
  const nfdresult_t result = NFD_SaveDialogU8(&path, filters, 1, nullptr, "pixelart.png");
  if (result != NFD_OKAY) {
    if (result == NFD_ERROR) {
      SDL_Log("NFD_SaveDialogU8 failed: %s", NFD_GetError());
    }
    return;
  }

  SDL_Surface* surface = pixelart_app::SurfaceViewOf(lastPixelatedImage_);
  if (!surface) {
    SDL_Log("SaveResultDialog: SurfaceViewOf failed");
  } else {
    if (!IMG_SavePNG(surface, path)) {
      SDL_Log("IMG_SavePNG failed for '%s': %s", path, SDL_GetError());
    }
    SDL_DestroySurface(surface);
  }
  NFD_FreePathU8(path);
}

void App::Run() {
  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      ImGui_ImplSDL3_ProcessEvent(&event);
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
    }

    ImGui_ImplSDLRenderer3_NewFrame();
    ImGui_ImplSDL3_NewFrame();
    ImGui::NewFrame();

    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

    bool changed = false;
    bool openClicked = false;
    bool saveClicked = false;
    ui_panel::DrawControls(params_, changed, openClicked, saveClicked);
    if (changed) {
      dirty_ = true;
      lastEditTicks_ = SDL_GetTicks();
    }
    if (openClicked) {
      OpenImageDialog();
    }
    if (saveClicked) {
      SaveResultDialog();
    }

    ImGui::Begin("Original");
    if (originalTexture_.Texture()) {
      ImGui::Image(originalTexture_.Texture(),
                   ImVec2(static_cast<float>(originalTexture_.Width()), static_cast<float>(originalTexture_.Height())));
    }
    ImGui::End();

    ImGui::Begin("Pixelated Preview");
    if (pixelatedTexture_.Texture()) {
      ImGui::Image(
          pixelatedTexture_.Texture(),
          ImVec2(static_cast<float>(pixelatedTexture_.Width()), static_cast<float>(pixelatedTexture_.Height())));
    }
    ImGui::End();

    if (dirty_ && (SDL_GetTicks() - lastEditTicks_) >= kDebounceMs) {
      RecomputePixelated();
      dirty_ = false;
    }

    ImGui::Render();
    SDL_SetRenderDrawColor(renderer_, 30, 30, 30, 255);
    SDL_RenderClear(renderer_);
    ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), renderer_);
    SDL_RenderPresent(renderer_);
  }
}

void App::Shutdown() {
  NFD_Quit();

  ImGui_ImplSDLRenderer3_Shutdown();
  ImGui_ImplSDL3_Shutdown();
  ImGui::DestroyContext();

  if (renderer_) {
    SDL_DestroyRenderer(renderer_);
  }
  if (window_) {
    SDL_DestroyWindow(window_);
  }
  SDL_Quit();
}

}  // namespace pixelart_app
