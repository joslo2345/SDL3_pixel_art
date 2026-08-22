#include "ui_panel.hpp"

#include <imgui.h>

namespace pixelart_app::ui_panel {

namespace {
constexpr const char* kDitherModeNames[] = {"None", "Bayer 4x4", "Bayer 8x8", "Floyd-Steinberg"};
constexpr pixelart::DitherMode kDitherModes[] = {
    pixelart::DitherMode::None,
    pixelart::DitherMode::Bayer4x4,
    pixelart::DitherMode::Bayer8x8,
    pixelart::DitherMode::FloydSteinberg,
};
constexpr int kDitherModeCount = 4;
}  // namespace

void DrawControls(pixelart::PipelineParams& params, bool& changed, bool& openClicked, bool& saveClicked) {
  ImGui::Begin("Controls");
  if (ImGui::SliderInt("Block Size", &params.blockSize, 1, 64)) {
    changed = true;
  }
  if (ImGui::SliderInt("Palette Size (K)", &params.paletteSize, 2, 256)) {
    changed = true;
  }

  int currentIndex = 0;
  for (int i = 0; i < kDitherModeCount; ++i) {
    if (kDitherModes[i] == params.dither) {
      currentIndex = i;
      break;
    }
  }
  if (ImGui::Combo("Dither", &currentIndex, kDitherModeNames, kDitherModeCount)) {
    params.dither = kDitherModes[currentIndex];
    changed = true;
  }

  ImGui::Separator();
  if (ImGui::Button("Open Image...")) {
    openClicked = true;
  }
  ImGui::SameLine();
  if (ImGui::Button("Save Result...")) {
    saveClicked = true;
  }

  ImGui::End();
}

}  // namespace pixelart_app::ui_panel
