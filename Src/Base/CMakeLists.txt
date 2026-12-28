# ----------------------------------------------------------------------------
# Base: static library with general utilities (streams, MSB serialization,
# ZIP archives, windowing helpers, asserts). Includes the bundled miniz C
# library for ZIP support.
# ----------------------------------------------------------------------------

# ----------------------------------------------------------------------------
# Source files compiled into the library.
# CMake does not glob sources; new .cpp/.c files must be listed here.
# ----------------------------------------------------------------------------
set(BASE_SOURCES
    Archive/kmbArchive.cpp
    Archive/kmbZipArchive.cpp
    Archive/miniz/miniz.c
    Debug/kmbAsserts.cpp
    File/kmbFile.cpp
    Msb/kmbBinaryMsbReader.cpp
    Msb/kmbBinaryMsbWriter.cpp
    Msb/kmbMsb.cpp
    Msb/kmbMsbManager.cpp
    Msb/kmbTextMsbReader.cpp
    Msb/kmbTextMsbWriter.cpp
    Timer/kmbPrecisionTimer.cpp
    Window/kmbDialogBox.cpp
    Window/kmbWindow.cpp
    Stream/kmbFileInputStream.cpp
    Stream/kmbFileOutputStream.cpp
    Stream/kmbInputStream.cpp
    Stream/kmbMemoryInputStream.cpp
    Stream/kmbMemoryOutputStream.cpp
    Stream/kmbOutputStream.cpp
    PCH_kmbBase.cpp
)

# ----------------------------------------------------------------------------
# Headers and inline files.
# Not compiled, but listed so they appear in IDE project trees.
# ----------------------------------------------------------------------------
set(BASE_HEADERS
    Archive/kmbArchive.h
    Archive/kmbZipArchive.h
    Archive/miniz/miniz.h
    Misc/kmbRefCountedObject.h
    Misc/kmbSingleton.h
    Debug/kmbAsserts.h
    File/kmbFile.h
    File/kmbFile.inl
    Misc/kmbSmartPtr.h
    Msb/kmbBinaryMsbReader.h
    Msb/kmbBinaryMsbWriter.h
    Msb/kmbMsb.h
    Msb/kmbMsbManager.h
    Msb/kmbTextMsbReader.h
    Msb/kmbTextMsbWriter.h
    Timer/kmbPrecisionTimer.h
    Timer/kmbPrecisionTimer.inl
    Window/kmbDialogBox.h
    Window/kmbWindow.h
    Stream/kmbFileInputStream.h
    Stream/kmbFileOutputStream.h
    Stream/kmbInputStream.h
    Stream/kmbInputStream.inl
    Stream/kmbMemoryInputStream.h
    Stream/kmbMemoryOutputStream.h
    Stream/kmbOutputStream.h
    Stream/kmbOutputStream.inl
    Stream/kmbStreamTypes.h
    kmbGlobalDefs.h
    kmbGlobalOptions_Debug.h
    kmbGlobalOptions_Release.h
    PCH_kmbBase.h
)

# ----------------------------------------------------------------------------
# Library target.
# ----------------------------------------------------------------------------
add_library(Base STATIC ${BASE_SOURCES} ${BASE_HEADERS})

# Shared C++17 / runtime / warning settings (see the root CMakeLists.txt).
cpcphoenix_set_common_options(Base)

# Debug/Release selects the KM_DEBUG_BUILD or KM_RELEASE_BUILD macro that
# kmbGlobalDefs.h needs. _LIB marks a static library build.
target_compile_definitions(Base PRIVATE
    _LIB
    $<$<CONFIG:Debug>:KM_DEBUG_BUILD>
    $<$<NOT:$<CONFIG:Debug>>:KM_RELEASE_BUILD>
)

# Public include path, so other targets can include these headers directly.
target_include_directories(Base PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

# ----------------------------------------------------------------------------
# Precompiled header.
# PCH_kmbBase.h is compiled once and reused by every C++ file in this target.
# miniz.c is C, so it is excluded automatically (the PCH is C++-only).
# ----------------------------------------------------------------------------
target_precompile_headers(Base PRIVATE
    "$<$<COMPILE_LANGUAGE:CXX>:${CMAKE_CURRENT_SOURCE_DIR}/PCH_kmbBase.h>"
)

# ----------------------------------------------------------------------------
# IDE grouping.
# Mirrors the folder layout in the IDE tree. Folder placement is only used by
# IDEs that support target folders.
# ----------------------------------------------------------------------------
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${BASE_SOURCES} ${BASE_HEADERS})

set_target_properties(Base PROPERTIES FOLDER "Libraries")
