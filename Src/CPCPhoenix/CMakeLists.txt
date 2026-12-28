# ----------------------------------------------------------------------------
# CPCPhoenix: the Windows GUI application (Win32 window, Direct3D 11 video,
# waveOut audio, ImGui UI, debugger, command-line parsing). Links the Base,
# AmstradCPC and Gui libraries.
# ----------------------------------------------------------------------------

# ----------------------------------------------------------------------------
# Source files compiled into the executable.
# ----------------------------------------------------------------------------
set(CPCPHOENIX_SOURCES
    Application.cpp
    AppWindow.cpp
    Debugger.cpp
    Main.cpp
    RenderingApi.cpp
    Settings.cpp
    SnaSnapshotReadWrite.cpp
    SoundAnalyzer.cpp
    stdafx.cpp
    TextureVideoOutput.cpp
    WindowsKeyStateProvider.cpp
    WinSoundOutput.cpp
)

# ----------------------------------------------------------------------------
# Headers.
# Not compiled, but listed so they appear in IDE project trees.
# WinVideoOutput.h/.cpp are legacy and deliberately not built.
# ----------------------------------------------------------------------------
set(CPCPHOENIX_HEADERS
    Application.h
    AppWindow.h
    Debugger.h
    RenderingApi.h
    res/Resource.h
    Settings.h
    SnaSnapshotReadWrite.h
    SoundAnalyzer.h
    stdafx.h
    TextureVideoOutput.h
    WindowsKeyStateProvider.h
    WinSoundOutput.h
)

# ----------------------------------------------------------------------------
# Windows resources: the .rc script, its .rc2 companion, icon and toolbar bitmap.
# ----------------------------------------------------------------------------
set(CPCPHOENIX_RESOURCES
    res/CPCPhoenix.rc
    res/CPCPhoenix.rc2
    res/CPCPhoenix.ico
    res/Toolbar.bmp
)

# ----------------------------------------------------------------------------
# Executable target.
# WIN32 makes it a GUI-subsystem application (no console window).
# ----------------------------------------------------------------------------
add_executable(CPCPhoenix WIN32
    ${CPCPHOENIX_SOURCES}
    ${CPCPHOENIX_HEADERS}
    ${CPCPHOENIX_RESOURCES}
)

# Shared C++17 / runtime / warning settings (see the root CMakeLists.txt).
cpcphoenix_set_common_options(CPCPhoenix)

# Selects KM_DEBUG_BUILD or KM_RELEASE_BUILD and the Windows-only macros.
target_compile_definitions(CPCPhoenix PRIVATE
    _WINDOWS
    $<$<CONFIG:Debug>:KM_DEBUG_BUILD>
    $<$<NOT:$<CONFIG:Debug>>:KM_RELEASE_BUILD>
)

# Release builds keep debug information (/Zi) so the optimized exe can still be
# symbolized and profiled.
target_compile_options(CPCPhoenix PRIVATE $<$<CONFIG:Release>:/Zi>)

# Extra include directory for the resource header "resource.h" in res/.
target_include_directories(CPCPhoenix PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_SOURCE_DIR}/res"
)

# ----------------------------------------------------------------------------
# Dependencies: project libraries, then Windows system libraries.
#   winmm      waveOut audio
#   comctl32   common controls
#   d3d11      Direct3D 11 rendering
# ----------------------------------------------------------------------------
target_link_libraries(CPCPhoenix PRIVATE
    AmstradCPC
    Base
    Gui
    winmm
    comctl32
    d3d11
)

# ----------------------------------------------------------------------------
# Linker options.
#   /MANIFEST:NO      no embedded manifest (the project does not use one)
#   /DYNAMICBASE:NO   keep the original fixed base address behavior
#   Release only: /DEBUG writes the PDB, /OPT:REF and /OPT:ICF remove unused code
#   and fold identical functions.
# ----------------------------------------------------------------------------
target_link_options(CPCPhoenix PRIVATE
    /MANIFEST:NO
    /DYNAMICBASE:NO
    $<$<CONFIG:Release>:/DEBUG>
    $<$<CONFIG:Release>:/OPT:REF>
    $<$<CONFIG:Release>:/OPT:ICF>
)

# 32-bit only: disables the Safe SEH table, which the original 32-bit build also omitted.
if(CPCPHOENIX_ARCHITECTURE STREQUAL "Win32")
    target_link_options(CPCPhoenix PRIVATE /SAFESEH:NO)
endif()

# ----------------------------------------------------------------------------
# Precompiled header (stdafx.h, the application-wide header set).
# ----------------------------------------------------------------------------
target_precompile_headers(CPCPhoenix PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/stdafx.h")

# ----------------------------------------------------------------------------
# Output names and locations.
# Executables are named CPCPhoenix_<arch>_<config>.exe and written to
# Bin/CPCPhoenix/, which the emulator expects as its working directory.
# ----------------------------------------------------------------------------
set(CPCPHOENIX_OUTPUT_BASENAME "CPCPhoenix_${CPCPHOENIX_ARCHITECTURE}")
set_target_properties(CPCPhoenix PROPERTIES
    OUTPUT_NAME_DEBUG "${CPCPHOENIX_OUTPUT_BASENAME}_Debug"
    OUTPUT_NAME_RELEASE "${CPCPHOENIX_OUTPUT_BASENAME}_Release"
    RUNTIME_OUTPUT_DIRECTORY "${CPCPHOENIX_RUNTIME_DIR}"
)

# Multi-config generators (such as Ninja Multi-Config or Visual Studio) can
# add a per-configuration subdirectory; this keeps the exe in Bin/CPCPhoenix/
# for every configuration.
foreach(CONFIGURATION IN ITEMS DEBUG RELEASE)
    set_target_properties(CPCPhoenix PROPERTIES
        "RUNTIME_OUTPUT_DIRECTORY_${CONFIGURATION}" "${CPCPHOENIX_RUNTIME_DIR}"
    )
endforeach()

# ----------------------------------------------------------------------------
# IDE grouping (folder layout only; IDE-specific display).
# ----------------------------------------------------------------------------
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES
    ${CPCPHOENIX_SOURCES}
    ${CPCPHOENIX_HEADERS}
    ${CPCPHOENIX_RESOURCES}
)
