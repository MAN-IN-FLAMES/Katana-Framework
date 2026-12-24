# Copyright (c) 2026 MAN IN FLAMES (https://github.com/MAN-IN-FLAMES)
# SPDX-License-Identifier: MIT NON-AI License

cmake_minimum_required(VERSION 3.31...4.5)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(KatanaProj VERSION 1.0 LANGUAGES C CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/Katana/bin)

# todo: maybe the ability to build katana as static
add_library(KatanaLib SHARED)
add_library(Katana ALIAS KatanaLib)
set_target_properties(KatanaLib PROPERTIES OUTPUT_NAME "Katana")

include(GenerateExportHeader)

generate_export_header(
  KatanaLib
  BASE_NAME        KTN
  EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/generated/Katana/export.h
)

include(GNUInstallDirs)

target_include_directories(
  KatanaLib PUBLIC
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/generated>
  $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

file(GLOB KTN_SRC CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
target_sources(KatanaLib PRIVATE ${KTN_SRC})

install(
  TARGETS             KatanaLib
  EXPORT              KatanaTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

install(
  DIRECTORY   ${CMAKE_CURRENT_SOURCE_DIR}/include/
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(
  FILES       ${CMAKE_CURRENT_BINARY_DIR}/generated/Katana/export.h
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

set(KTN_INSTALL_DIR ${CMAKE_INSTALL_LIBDIR}/cmake/Katana)

include(CMakePackageConfigHelpers)

configure_package_config_file(
  ${CMAKE_SOURCE_DIR}/cmake/KatanaConfig.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/KatanaConfig.cmake
  INSTALL_DESTINATION ${KTN_INSTALL_DIR}
)

write_basic_package_version_file(
  ${CMAKE_CURRENT_BINARY_DIR}/KatanaConfigVersion.cmake
  VERSION       ${PROJECT_VERSION}
  COMPATIBILITY SameMajorVersion
)

install(
  EXPORT      KatanaTargets
  FILE        KatanaTargets.cmake
  DESTINATION ${KTN_INSTALL_DIR}
)

install(
  FILES
  ${CMAKE_CURRENT_BINARY_DIR}/KatanaConfig.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/KatanaConfigVersion.cmake
  DESTINATION ${KTN_INSTALL_DIR}
)

include(${CMAKE_SOURCE_DIR}/cmake/CPM.cmake)

# todo: maybe the ability to build sdl3 as static
set(SDL_SHARED ON CACHE BOOL "" FORCE)
set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)

CPMAddPackage(
  NAME              SDL3
  GITHUB_REPOSITORY libsdl-org/SDL
  GIT_TAG           release-3.4.22
  GIT_SHALLOW       TRUE
)

add_library(glad STATIC)
set(GLAD_DIR ${CMAKE_SOURCE_DIR}/vendor/glad)
target_sources(glad PRIVATE ${GLAD_DIR}/src/glad.c)
target_include_directories(glad PUBLIC ${GLAD_DIR}/include)

target_link_libraries(
  KatanaLib PRIVATE
  $<BUILD_LOCAL_INTERFACE:$<TARGET_LINKER_FILE:SDL3-shared>>
  $<BUILD_LOCAL_INTERFACE:SDL3::Headers>
  glad
)