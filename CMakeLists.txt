# ----------------------------------------------------------------------------
# CPCPhoenix top-level CMake project.
#
# Configure through CMakePresets.json, from any CMake-aware IDE or the command
# line (`cmake --preset <name>`). Run from a shell where the MSVC environment is
# loaded (for example, a Developer or Native Tools prompt), which also puts
# cmake and ninja on PATH.
# ----------------------------------------------------------------------------

cmake_minimum_required(VERSION 3.24)

project(CPCPhoenix LANGUAGES C CXX)

# ----------------------------------------------------------------------------
# Platform and toolchain checks.
# The code is Win32/Direct3D 11 based and is only built with MSVC today.
# ----------------------------------------------------------------------------
if(NOT WIN32)
    message(FATAL_ERROR "CPCPhoenix currently supports Windows only. The emulation and UI still require Windows-specific backends.")
endif()

if(NOT MSVC)
    message(FATAL_ERROR "CPCPhoenix currently requires the MSVC toolchain.")
endif()

# ----------------------------------------------------------------------------
# Build configurations.
# Multi-config generators (such as Ninja Multi-Config) build Debug and Release
# from one configure step; this pins the list to the two we use.
# ----------------------------------------------------------------------------
if(CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_CONFIGURATION_TYPES "Debug;Release" CACHE STRING "Available build configurations" FORCE)
endif()

# ----------------------------------------------------------------------------
# Target architecture.
# Detected from the compiler's pointer size: 8 bytes is x64, 4 bytes is Win32.
# The presets set CPCPHOENIX_EXPECTED_ARCHITECTURE so that configuring the
# 32-bit preset from a 64-bit shell (or the reverse) fails with a clear message.
# ----------------------------------------------------------------------------
if(CMAKE_SIZEOF_VOID_P EQUAL 8)
    set(CPCPHOENIX_ARCHITECTURE "x64")
elseif(CMAKE_SIZEOF_VOID_P EQUAL 4)
    set(CPCPHOENIX_ARCHITECTURE "Win32")
else()
    message(FATAL_ERROR "CPCPhoenix currently supports only x64 and Win32 architectures.")
endif()

if(DEFINED CPCPHOENIX_EXPECTED_ARCHITECTURE AND NOT CPCPHOENIX_EXPECTED_ARCHITECTURE STREQUAL CPCPHOENIX_ARCHITECTURE)
    message(FATAL_ERROR "This preset expects a ${CPCPHOENIX_EXPECTED_ARCHITECTURE} compiler, but the active compiler builds ${CPCPHOENIX_ARCHITECTURE}. Load the matching x86 or x64 MSVC environment, or use the other preset.")
endif()

# ----------------------------------------------------------------------------
# Output locations.
# The emulator loads ROMs, Settings.msb and snapshots relative to its working
# directory, so executables are written to Bin/CPCPhoenix/.
# ----------------------------------------------------------------------------
set(CPCPHOENIX_RUNTIME_DIR "${CMAKE_CURRENT_SOURCE_DIR}/Bin/CPCPhoenix")

# Groups targets into folders in IDEs that support target folders.
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

# ----------------------------------------------------------------------------
# Shared target options.
# Applied to every target so the settings match the original project:
# C++17, static MSVC runtime, /W3, and UTF-8 source encoding.
# ----------------------------------------------------------------------------
function(cpcphoenix_set_common_options target)
    set_target_properties(${target} PROPERTIES
        CXX_STANDARD 17
        CXX_STANDARD_REQUIRED YES
        CXX_EXTENSIONS NO
        MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
        INTERPROCEDURAL_OPTIMIZATION_RELEASE TRUE
    )

    target_compile_options(${target} PRIVATE /W3 /utf-8)

    if(CPCPHOENIX_ARCHITECTURE STREQUAL "Win32")
        target_compile_definitions(${target} PRIVATE WIN32)
    endif()
endfunction()

# ----------------------------------------------------------------------------
# Subprojects, in dependency order.
# Each directory defines one target: Base (utilities and miniz),
# AmstradCPC (emulation core), Gui (vendored Dear ImGui), and CPCPhoenix (the
# Windows application that links the other three).
# ----------------------------------------------------------------------------
add_subdirectory(Src/Base)
add_subdirectory(Src/AmstradCPC)
add_subdirectory(Src/Gui)
add_subdirectory(Src/CPCPhoenix)
