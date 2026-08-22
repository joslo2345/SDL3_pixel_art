add_executable(pixelart_app
  src/main.cpp
  src/app.cpp
  src/ui_panel.cpp
  src/texture_view.cpp
  src/sdl_image_bridge.cpp
)

target_link_libraries(pixelart_app PRIVATE SDL3::SDL3 SDL3_image::SDL3_image pixelart_core imgui nfd::nfd)

target_compile_definitions(pixelart_app PRIVATE
  PIXELART_TEST_IMAGE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets/test_images"
)
