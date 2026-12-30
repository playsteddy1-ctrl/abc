cmake_minimum_required(VERSION 3.24)
project(Aetherium LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Fetch dependencies automatically or supply vendor/ subdirectories
include(FetchContent)

FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.91.5
)

FetchContent_MakeAvailable(nlohmann_json imgui)

add_library(imgui_dx12 STATIC
    ${imgui_SOURCE_DIR}/imgui.cpp
    ${imgui_SOURCE_DIR}/imgui_draw.cpp
    ${imgui_SOURCE_DIR}/imgui_tables.cpp
    ${imgui_SOURCE_DIR}/imgui_widgets.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_dx12.cpp
    ${imgui_SOURCE_DIR}/backends/imgui_impl_win32.cpp
)
target_include_directories(imgui_dx12 PUBLIC
    ${imgui_SOURCE_DIR}
    ${imgui_SOURCE_DIR}/backends
)

file(GLOB_RECURSE AETHERIUM_SOURCES
    "src/core/*.cpp"
    "src/ui/*.cpp"
    "src/modules/*.cpp"
)

add_library(Aetherium SHARED ${AETHERIUM_SOURCES})

target_include_directories(Aetherium PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

target_link_libraries(Aetherium PRIVATE
    imgui_dx12
    nlohmann_json::nlohmann_json
    d3d12.lib
    dxgi.lib
    dxguid.lib
    dwmapi.lib
)

if (MSVC)
    target_compile_options(Aetherium PRIVATE /W4 /permissive- /O2 /EHsc /MP)
    target_compile_definitions(Aetherium PRIVATE
        WIN32_LEAN_AND_MEAN
        NOMINMAX
        _UNICODE
        UNICODE
    )
endif()

# Also build optional standalone preview host for testing without a target app
add_executable(AetheriumPreview WIN32
    "preview/StandaloneHost.cpp"
)
target_include_directories(AetheriumPreview PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(AetheriumPreview PRIVATE
    Aetherium
    imgui_dx12
    nlohmann_json::nlohmann_json
    d3d12.lib
    dxgi.lib
    dxguid.lib
)
