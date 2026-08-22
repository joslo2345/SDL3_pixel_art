#pragma once

#include "pixelart/pipeline.hpp"

namespace pixelart_app::ui_panel {

// Draws the "Controls" dockable panel. Sets changed=true if any pipeline
// parameter was edited this frame (caller decides when to actually
// recompute), and openClicked/saveClicked=true if the corresponding button
// was pressed this frame.
void DrawControls(pixelart::PipelineParams& params, bool& changed, bool& openClicked, bool& saveClicked);

}  // namespace pixelart_app::ui_panel
