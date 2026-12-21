cmake_minimum_required(VERSION 3.22.1)
project(SnipedXlient VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(SH_URL "https://github.com")
string(APPEND SH_URL "/bytedance/android-inline-hook/archive/refs/tags/v1.0.10.zip")

set(IMGUI_URL "https://github.com")
string(APPEND IMGUI_URL "/ocornut/imgui/archive/refs/tags/v1.91.5.zip")

# 1. Download ShadowHook without running its internal CMakeLists.txt
FetchContent_Declare(
    shadowhook
    URL "${SH_URL}"
    SOURCE_SUBDIR non_existent
)
FetchContent_MakeAvailable(shadowhook)

set(SH_CPP_DIR "${shadowhook_SOURCE_DIR}/shadowhook/src/main/cpp")
file(GLOB SH_SOURCES
    "${SH_CPP_DIR}/*.c"
    "${SH_CPP_DIR}/arch/arm64/*.c"
    "${SH_CPP_DIR}/common/*.c"
    "${SH_CPP_DIR}/third_party/xdl/*.c"
)

add_library(shadowhook STATIC ${SH_SOURCES})
target_include_directories(shadowhook PUBLIC
    "${SH_CPP_DIR}/include"
    PRIVATE
    "${SH_CPP_DIR}"
    "${SH_CPP_DIR}/arch/arm64"
    "${SH_CPP_DIR}/common"
    "${SH_CPP_DIR}/third_party/xdl"
)
target_compile_options(shadowhook PRIVATE -w -std=gnu11)

# 2. Download Dear ImGui
FetchContent_Declare(
    imgui
    URL "${IMGUI_URL}"
)
FetchContent_MakeAvailable(imgui)

add_library(imgui STATIC
    "${imgui_SOURCE_DIR}/imgui.cpp"
    "${imgui_SOURCE_DIR}/imgui_draw.cpp"
    "${imgui_SOURCE_DIR}/imgui_tables.cpp"
    "${imgui_SOURCE_DIR}/imgui_widgets.cpp"
    "${imgui_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(imgui PUBLIC
    "${imgui_SOURCE_DIR}"
    "${imgui_SOURCE_DIR}/backends"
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
