cmake_minimum_required (VERSION 4.0)

project ("PhotonRender" LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 23)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)

set (CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

file (GLOB_RECURSE SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable (${PROJECT_NAME} ${SOURCES})

target_compile_definitions (${PROJECT_NAME} PRIVATE SFML_STATIC)

target_include_directories (${PROJECT_NAME} PRIVATE 
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_CURRENT_SOURCE_DIR}/include/SFML"
)

set (SFML_LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/include/SFML/lib")

target_link_libraries (${PROJECT_NAME} PRIVATE
    "${SFML_LIB_DIR}/sfml-graphics-s.lib"
    "${SFML_LIB_DIR}/sfml-window-s.lib"
    "${SFML_LIB_DIR}/sfml-system-s.lib"
    "${SFML_LIB_DIR}/freetype.lib"
    winmm
    gdi32
    opengl32
    shell32
    user32
    advapi32
    ole32
)

target_compile_options (${PROJECT_NAME} PRIVATE
    /EHsc
    /W4

    $<$<CONFIG:Release>:
        /O2
    >
)
