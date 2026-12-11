cmake_minimum_required(VERSION 3.20)

project(owl
  VERSION 0.1.0
  DESCRIPTION "Oliveira Window Layer"
  LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# useful for clangd (zed) -> /build/compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if (NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(OWL_BUILD_SAMPLES "Build the programs in '/samples'" OFF)
option(OWL_SANITIZE "Build with AddressSanitizer + UBSan (libsan libubsan)" OFF)

add_library(owl_compile_options INTERFACE)
target_compile_options(owl_compile_options INTERFACE -Wall -Wextra)
if (OWL_SANITIZE)
  target_compile_options(owl_compile_options
  INTERFACE
    -fsanitize=address,undefined
    -fno-omit-frame-pointer
  )
  target_link_options(owl_compile_options
  INTERFACE
    -fsanitize=address,undefined
  )
endif()

# --------------------------------
# DEPENDENCIES: libwayland-devel, xdg-shell protocol
#
#   Fedora: sudo dnf install wayland-devel wayland-protocols-devel
# -------------------------------

find_package(PkgConfig REQUIRED)
pkg_check_modules(WAYLAND_CLIENT REQUIRED IMPORTED_TARGET wayland-client)
pkg_get_variable(WAYLAND_PROTOCOLS_DIR wayland-protocols pkgdatadir)
find_program(WAYLAND_SCANNER wayland-scanner REQUIRED)

if (NOT WAYLAND_PROTOCOLS_DIR)
  message(FATAL_ERROR "wayland-protocols not found")
endif()

set(XDG_SHELL_XML ${WAYLAND_PROTOCOLS_DIR}/stable/xdg-shell/xdg-shell.xml)
if (NOT EXISTS ${XDG_SHELL_XML})
  message(FATAL_ERROR "xdg-shell not found at ${XDG_SHELL_XML}")
endif()

set(PROTOCOL_GEN_DIR ${CMAKE_CURRENT_BINARY_DIR}/generated)
file(MAKE_DIRECTORY ${PROTOCOL_GEN_DIR}/xdg)

add_custom_command(
  OUTPUT ${PROTOCOL_GEN_DIR}/xdg/xdg-shell.h
  COMMAND ${WAYLAND_SCANNER} client-header ${XDG_SHELL_XML} ${PROTOCOL_GEN_DIR}/xdg/xdg-shell.h
  DEPENDS ${XDG_SHELL_XML}
  VERBATIM
)

add_custom_command(
  OUTPUT ${PROTOCOL_GEN_DIR}/xdg/xdg-shell.c
  COMMAND ${WAYLAND_SCANNER} private-code ${XDG_SHELL_XML} ${PROTOCOL_GEN_DIR}/xdg/xdg-shell.c
  DEPENDS ${XDG_SHELL_XML}
  VERBATIM
)

add_library(owl_protocols
STATIC
  ${PROTOCOL_GEN_DIR}/xdg/xdg-shell.c
  ${PROTOCOL_GEN_DIR}/xdg/xdg-shell.h
)

target_include_directories(owl_protocols PUBLIC ${PROTOCOL_GEN_DIR})
target_link_libraries(owl_protocols PUBLIC PkgConfig::WAYLAND_CLIENT)

add_subdirectory(src)

if (OWL_BUILD_SAMPLES)
  add_subdirectory(samples)
  message("Samples included")
endif()
