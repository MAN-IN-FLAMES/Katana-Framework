# Copyright (c) 2026 MAN IN FLAMES (https://github.com/MAN-IN-FLAMES)
# SPDX-License-Identifier: MIT NON-AI License

cmake_minimum_required(VERSION 3.31...4.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(katana_proj VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/katana/bin)

add_library(katana_lib SHARED)
add_library(katana::katana ALIAS katana_lib)

target_include_directories(katana_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

file(GLOB KTN_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
target_sources(katana_lib PRIVATE ${KTN_SRC})

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

CPMAddPackage(
  NAME              SDL3
  GITHUB_REPOSITORY libsdl-org/SDL
  GIT_TAG           release-3.4.22
  GIT_SHALLOW       TRUE
)

target_link_libraries(katana_lib PRIVATE SDL3::SDL3)