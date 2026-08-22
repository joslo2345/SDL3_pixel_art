cmake_minimum_required(VERSION 3.21)
project(SDL3PixelArt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE RelWithDebInfo CACHE STRING "" FORCE)
endif()

option(PIXELART_BUILD_TESTS "Build unit tests" ON)

include(FetchContent)

# --- SDL3 (vendored: never find_package this, see docs/BUILDING.md) ---
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3
  GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
  GIT_TAG        release-3.4.14
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SDL3)

# --- SDL3_image (vendored: bundled libpng/zlib/jpeg, no system deps required) ---
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_VENDORED ON CACHE BOOL "" FORCE)
set(SDLIMAGE_PNG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_JPG ON CACHE BOOL "" FORCE)
set(SDLIMAGE_AVIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_WEBP OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_BMP OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_GIF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_LBM OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PCX OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_PNM OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_QOI OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_SVG OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_TGA OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XCF OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XPM OFF CACHE BOOL "" FORCE)
set(SDLIMAGE_XV OFF CACHE BOOL "" FORCE)
FetchContent_Declare(SDL3_image
  GIT_REPOSITORY https://github.com/libsdl-org/SDL_image.git
  GIT_TAG        release-3.4.4
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(SDL3_image)

# --- Dear ImGui (docking branch; no CMakeLists.txt ships in the repo, so
#     cmake/BuildImGui.cmake manually defines the target after fetching) ---
FetchContent_Declare(imgui
  GIT_REPOSITORY https://github.com/ocornut/imgui.git
  GIT_TAG        fd13a1e8923a0a7077b404fc36fd063b25a0c0b5  # docking branch tip, resolved 2026-08-22
  GIT_SHALLOW    FALSE
)
FetchContent_MakeAvailable(imgui)
include(cmake/BuildImGui.cmake)

# --- nativefiledialog-extended (native Open/Save dialogs; ships its own CMakeLists.txt) ---
set(NFD_PORTAL ON CACHE BOOL "" FORCE)  # Linux: use xdg-desktop-portal instead of requiring GTK3 dev headers
FetchContent_Declare(nfd
  GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
  GIT_TAG        v1.3.0
  GIT_SHALLOW    TRUE
)
FetchContent_MakeAvailable(nfd)

add_subdirectory(core)
add_subdirectory(app)

if(PIXELART_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
