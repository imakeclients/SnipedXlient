cmake_minimum_required(VERSION 3.22.1)
project(SnipedXlient VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 1. ShadowHook (compiled directly as static library, no -Werror)
set(SH_CPP_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/shadowhook/shadowhook/src/main/cpp")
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

# 2. Dear ImGui (OpenGL ES 3 backend)
set(IMGUI_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/imgui")
add_library(imgui STATIC
    "${IMGUI_DIR}/imgui.cpp"
    "${IMGUI_DIR}/imgui_draw.cpp"
    "${IMGUI_DIR}/imgui_tables.cpp"
    "${IMGUI_DIR}/imgui_widgets.cpp"
    "${IMGUI_DIR}/backends/imgui_impl_opengl3.cpp"
)
target_include_directories(imgui PUBLIC
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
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
