# ----------------------------------------------------------------------------
# AmstradCPC: static library with the CPC emulation core (Z80 CPU, Gate
# Array, CRTC, PPI, PSG, FDC, disk/tape, snapshots). Depends on Base.
# ----------------------------------------------------------------------------

# ----------------------------------------------------------------------------
# Source files compiled into the library.
# New .cpp files must be listed here.
# ----------------------------------------------------------------------------
set(AMSTRADCPC_SOURCES
    cpcCdtTape.cpp
    cpcCpu.cpp
    cpcCpuToCpcInterface.cpp
    cpcCrtc.cpp
    cpcDisk.cpp
    cpcDiskDrive.cpp
    cpcDskDisk.cpp
    cpcFdc.cpp
    cpcGateArray.cpp
    cpcKeyboard.cpp
    cpcMachine.cpp
    cpcMemory.cpp
    cpcMemoryBlock.cpp
    cpcPasteInjector.cpp
    cpcPpi.cpp
    cpcPsg.cpp
    cpcSoundOutput.cpp
    cpcSubSystem.cpp
    cpcTape.cpp
    cpcTapeDeck.cpp
    cpcVideoOutput.cpp
    Snapshot.cpp
    stdafx.cpp
)

# ----------------------------------------------------------------------------
# Headers.
# Not compiled, but listed so they appear in IDE project trees.
# ----------------------------------------------------------------------------
set(AMSTRADCPC_HEADERS
    cpcCdtTape.h
    cpcCpu.h
    cpcCpuInterface.h
    cpcCpuToCpcInterface.h
    cpcCpu_MainOpcodes.h
    cpcCpu_OpcodesCB.h
    cpcCpu_OpcodesDD.h
    cpcCpu_OpcodesDDCB.h
    cpcCpu_OpcodesED.h
    cpcCpu_OpcodesFD.h
    cpcCpu_OpcodesFDCB.h
    cpcCrtc.h
    cpcDisk.h
    cpcDiskDrive.h
    cpcDskDisk.h
    cpcFdc.h
    cpcGateArray.h
    cpcKeyboard.h
    cpcKeyboardTypes.h
    cpcKeyStateProvider.h
    cpcMachine.h
    cpcMemory.h
    cpcMemoryBlock.h
    cpcPasteInjector.h
    cpcPpi.h
    cpcPsg.h
    cpcSoundOutput.h
    cpcSubSystem.h
    cpcTape.h
    cpcTapeDeck.h
    cpcTypes.h
    cpcVideoOutput.h
    cpcFdcListener.h
    Snapshot.h
    stdafx.h
)

# ----------------------------------------------------------------------------
# Library target.
# ----------------------------------------------------------------------------
add_library(AmstradCPC STATIC ${AMSTRADCPC_SOURCES} ${AMSTRADCPC_HEADERS})

# Shared C++17 / runtime / warning settings (see the root CMakeLists.txt).
cpcphoenix_set_common_options(AmstradCPC)

# Selects KM_DEBUG_BUILD or KM_RELEASE_BUILD for kmbGlobalDefs.h.
target_compile_definitions(AmstradCPC PRIVATE
    $<$<CONFIG:Debug>:KM_DEBUG_BUILD>
    $<$<NOT:$<CONFIG:Debug>>:KM_RELEASE_BUILD>
)

# Public include path so CPCPhoenix can include "cpcMachine.h" and similar.
target_include_directories(AmstradCPC PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")

# Public link dependency: anything linking AmstradCPC also gets Base.
target_link_libraries(AmstradCPC PUBLIC Base)

# ----------------------------------------------------------------------------
# Precompiled header (stdafx.h, the project-wide CPC header set).
# ----------------------------------------------------------------------------
target_precompile_headers(AmstradCPC PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/stdafx.h")

# ----------------------------------------------------------------------------
# IDE grouping (folder layout and target folder; IDE-specific display only).
# ----------------------------------------------------------------------------
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${AMSTRADCPC_SOURCES} ${AMSTRADCPC_HEADERS})

set_target_properties(AmstradCPC PROPERTIES FOLDER "Libraries")
