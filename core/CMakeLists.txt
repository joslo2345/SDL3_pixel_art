add_library(pixelart_core STATIC
  src/image.cpp
  src/downsample.cpp
  src/upscale.cpp
  src/palette_median_cut.cpp
  src/dither.cpp
  src/pipeline.cpp
)

target_include_directories(pixelart_core PUBLIC include)
