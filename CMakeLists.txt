cmake_minimum_required (VERSION 4.0)
project ("PhotonRender" LANGUAGES CXX)

set (CMAKE_CXX_STANDARD 23)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)

file (GLOB "SOURCES" CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
add_executable ("PhotonRender" "${SOURCES}")

target_include_directories ("PhotonRender" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
