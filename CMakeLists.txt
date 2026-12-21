cmake_minimum_required(VERSION 3.22.1)
project(SnipedXlient VERSION 0.1.0 LANGUAGES C CXX ASM)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(GH_HOST "https://github.com")

# 1. Fetch Dobby (arm64 inline hooking framework)
set(DOBBY_GENERATE_SHARED OFF CACHE BOOL "" FORCE)
set(DOBBY_DEBUG OFF CACHE BOOL "" FORCE)
set(DOBBY_BUILD_EXAMPLE OFF CACHE BOOL "" FORCE)
set(DOBBY_BUILD_TEST OFF CACHE BOOL "" FORCE)
set(Plugin.Android.BionicLinkerRestriction OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    dobby
    URL "${GH_HOST}/jmpews/Dobby/archive/refs/heads/master.zip"
)
FetchContent_MakeAvailable(dobby)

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

if(TARGET dobby_static)
    set(DOBBY_LIB dobby_static)
else()
    set(DOBBY_LIB dobby)
endif()

target_link_libraries(snipedxlient
    ${DOBBY_LIB}
    imgui
    ${log-lib}
    ${egl-lib}
    ${glesv3-lib}
)
