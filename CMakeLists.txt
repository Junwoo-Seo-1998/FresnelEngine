cmake_minimum_required(VERSION 3.16)
project(FresnelEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB_RECURSE ENGINE_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_SOURCE_DIR}/RenderingEngine/*.cpp"
)

set(IMGUI_SOURCES
    "${CMAKE_SOURCE_DIR}/Libs/imgui/imgui.cpp"
    "${CMAKE_SOURCE_DIR}/Libs/imgui/imgui_draw.cpp"
    "${CMAKE_SOURCE_DIR}/Libs/imgui/imgui_tables.cpp"
    "${CMAKE_SOURCE_DIR}/Libs/imgui/imgui_widgets.cpp"
    "${CMAKE_SOURCE_DIR}/Libs/imgui/imgui_demo.cpp"
)

add_executable(FresnelEngine
    ${ENGINE_SOURCES}
    ${IMGUI_SOURCES}
)

target_include_directories(FresnelEngine PRIVATE
    "${CMAKE_SOURCE_DIR}/RenderingEngine"
    "${CMAKE_SOURCE_DIR}/Libs/glm"
    "${CMAKE_SOURCE_DIR}/Libs/entt"
    "${CMAKE_SOURCE_DIR}/Libs/imgui"
    "${CMAKE_SOURCE_DIR}/Libs/stb_image"
)

target_compile_definitions(FresnelEngine PRIVATE
    GLM_ENABLE_EXPERIMENTAL
)

if(EMSCRIPTEN)
    set_target_properties(FresnelEngine PROPERTIES
        OUTPUT_NAME "index"
        SUFFIX ".html"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/dist"
    )

    target_compile_options(FresnelEngine PRIVATE
        -O2
        -Wno-deprecated-declarations
    )

    target_link_options(FresnelEngine PRIVATE
        -O2
        -sUSE_GLFW=3
        -sMAX_WEBGL_VERSION=2
        -sMIN_WEBGL_VERSION=2
        -sFULL_ES3=1
        -sALLOW_MEMORY_GROWTH=1
        -sINITIAL_MEMORY=67108864
        -sSTACK_SIZE=5242880
        -sNO_EXIT_RUNTIME=1
        "SHELL:--preload-file ${CMAKE_SOURCE_DIR}/Assets@Assets"
        "SHELL:--exclude-file *.ppm"
        "SHELL:--shell-file ${CMAKE_SOURCE_DIR}/web/shell.html"
    )
endif()
