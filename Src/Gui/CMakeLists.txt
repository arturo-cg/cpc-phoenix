# ----------------------------------------------------------------------------
# Gui: static library containing only the vendored Dear ImGui sources (the
# Win32 and Direct3D 11 backends are included). Application UI lives in
# Src/CPCPhoenix, not here. Do not edit the ImGui sources casually.
# ----------------------------------------------------------------------------

# ----------------------------------------------------------------------------
# Source files compiled into the library.
# ----------------------------------------------------------------------------
set(GUI_SOURCES
    DearImGui/imgui.cpp
    DearImGui/imgui_demo.cpp
    DearImGui/imgui_draw.cpp
    DearImGui/imgui_impl_dx11.cpp
    DearImGui/imgui_impl_win32.cpp
    DearImGui/imgui_tables.cpp
    DearImGui/imgui_widgets.cpp
)

# ----------------------------------------------------------------------------
# Headers, debugger visualizers (natvis) and step filters.
# Listed for IDE visibility; the .natvis and .natstepfilter files are used
# by Visual Studio's debugger and are not compiled.
# ----------------------------------------------------------------------------
set(GUI_HEADERS
    DearImGui/imconfig.h
    DearImGui/imgui.h
    DearImGui/imgui_impl_dx11.h
    DearImGui/imgui_impl_win32.h
    DearImGui/imgui_internal.h
    DearImGui/imstb_rectpack.h
    DearImGui/imstb_textedit.h
    DearImGui/imstb_truetype.h
)

# ----------------------------------------------------------------------------
# Library target.
# ----------------------------------------------------------------------------
add_library(Gui STATIC
    ${GUI_SOURCES}
    ${GUI_HEADERS}
    DearImGui/imgui.natvis
    DearImGui/imgui.natstepfilter
)

# Shared C++17 / runtime / warning settings (see the root CMakeLists.txt).
cpcphoenix_set_common_options(Gui)

target_compile_definitions(Gui PRIVATE _LIB)

# ----------------------------------------------------------------------------
# MSVC options for the vendored ImGui code.
#   /permissive-  standards-conforming parsing
#   /sdl          additional security checks
#   /Gy, /Oi      function-level linking and intrinsics (Release only)
# ----------------------------------------------------------------------------
target_compile_options(Gui PRIVATE
    /permissive-
    /sdl
    $<$<CONFIG:Release>:/Gy>
    $<$<CONFIG:Release>:/Oi>
)

# Public include path so the application can include "imgui.h" directly.
target_include_directories(Gui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/DearImGui")

# ----------------------------------------------------------------------------
# IDE grouping (folder layout and target folder; IDE-specific display only).
# ----------------------------------------------------------------------------
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES
    ${GUI_SOURCES}
    ${GUI_HEADERS}
    DearImGui/imgui.natvis
    DearImGui/imgui.natstepfilter
)

set_target_properties(Gui PROPERTIES FOLDER "Libraries")
