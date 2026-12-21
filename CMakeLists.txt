cmake_minimum_required(VERSION 3.22.1)
project(SnipedXlient VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(GH_HOST "https://github.com")

# 1. Fetch ShadowHook (Android arm64 inline hook library)
FetchContent_Declare(
    shadowhook
    URL "${GH_HOST}/bytedance/android-inline-hook/archive/refs/tags/v1.0.10.zip"
    SOURCE_SUBDIR shadowhook/src/main/cpp
)
FetchContent_MakeAvailable(shadowhook)
target_compile_options(shadowhook PRIVATE -Wno-error)

# 2. Fetch Dear ImGui (in-game overlay UI)
FetchContent_Declare(
    imgui
    URL "${GH_HOST}/ocornut/imgui/archive/refs/tags/v1.91.5.zip"
)
FetchContent_MakeAvailable(imgui)

# Build ImGui with OpenGL ES 3 backend
add_library(imgui STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp
)
target_include_directories(imgui PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)
target_compile_definitions(imgui PUBLIC IMGUI_IMPL_OPENGL_ES3)

# 3. Build SnipedXlient shared library
add_library(snipedxlient SHARED
    src/main.cpp
)

find_library(log-lib log)
find_library(egl-lib EGL)
find_library(glesv3-lib GLESv3)

target_link_libraries(snipedxlient
    shadowhook
    imgui
    ${log-lib}
    ${egl-lib}
    ${glesv3-lib}
)
