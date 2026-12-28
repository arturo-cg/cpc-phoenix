# CPCPhoenix

CPCPhoenix is an Amstrad CPC 464/664/6128 emulator for Windows, written in C++.

## Features

- Z80 CPU core
- CPC system emulation: Gate Array, CRTC, PPI, PSG (AY-3-8912), FDC
- Disk (`.dsk`) and tape (`.cdt`) support
- Integrated debugger and sound analyzer
- Snapshot save/load (`.sna`)
- Copy text on the host (e.g. a BASIC listing) and paste it into the emulated CPC

## Download

Get the latest release [here](https://github.com/arturo-cg/cpc-phoenix/releases/latest).

## Limitations

- The emulator supports custom ROMs and RAM expansions, but there's no UI for
  adding them yet — they can only be configured in code.
- Disk and tape emulation only supports read operations. Write operations are not
  supported for now.

## Building

CPCPhoenix builds with **CMake 3.31 or later**, **Ninja**, and the **MSVC**
compiler on Windows. Any MSVC installation works, such as Visual Studio or the
Build Tools with the C++ workload. Ninja and CMake ship with Visual Studio and
are also available from their own websites.

Both x64 (the default) and 32-bit x86 (Win32) builds are supported, in Debug
and Release configurations.

### Command line

Open a shell with the MSVC environment loaded, such as a *Developer PowerShell*
or *x64 Native Tools* prompt. It puts `cmake`, `ninja` and `cl` on `PATH`.
Use the **x86** environment for the 32-bit presets.

```powershell
cmake --preset windows-x64
cmake --build --preset windows-x64-release --parallel
```

The available configure and build presets are:

| Architecture | Shell environment | Configure preset | Build presets |
| --- | --- | --- | --- |
| x64 | x64 | `windows-x64` | `windows-x64-debug`, `windows-x64-release` |
| x86 (Win32) | x86 | `windows-win32` | `windows-win32-debug`, `windows-win32-release` |

Run the configure preset once before using its build presets. Intermediate files
are kept under `build\`, and output executables are written to `Bin\CPCPhoenix\`,
named `CPCPhoenix_{Platform}_{Configuration}.exe` (e.g.
`CPCPhoenix_x64_Release.exe`).

If a preset is run from the wrong environment (for example, a 32-bit preset
from an x64 shell), configuration stops with a message explaining which
environment to use.

### IDEs

Any IDE that supports CMake presets can open the repository root directly:

- **Visual Studio:** *File > Open > Folder*, then pick the build preset in the
  configuration dropdown.
- **CLion, Qt Creator, VS Code (with the CMake Tools extension):** open the
  folder and select the preset.

Visual Studio automatically uses the directory containing the target executable
as the debugger working directory. Since executables are written to
`Bin\CPCPhoenix\`, no extra debugger configuration is needed there. Other IDEs
may require setting the working directory explicitly in their run/debug
configuration.

If Visual Studio restores a preset but Build fails immediately with an empty
configuration name and no CMake output, select another preset and then reselect
the desired one. Alternatively, use *Project > Configure* for the selected
preset before building.

No IDE-generated solution or project files are needed or committed.

### Runtime requirements

The system ROM files (`OS`, `BASIC` and `AMSDOS`) must be present under
`Bin\CPCPhoenix\Roms\`, relative to the executable's working directory.

Make sure your working directory is set to `Bin\CPCPhoenix\` when you run it —
otherwise CPCPhoenix won't find the ROMs.

## Command-line options

| Option | Description |
| --- | --- |
| `--diskA <path>` | Insert a disk image into drive A |
| `--diskA_archive <path>` | Load a disk image for drive A from an archive |
| `--diskB <path>` | Insert a disk image into drive B |
| `--diskB_archive <path>` | Load a disk image for drive B from an archive |
| `--tape <path>` | Load a tape image |
| `--autotype <text>` | Inject text into the emulated CPC |

## Thanks

Special thanks to everyone who has contributed in any form, including:

- [Daniel Varela](https://github.com/danielvarelagil2) — fixed bugs and
  improved the audio emulation

## Legal

The CPC system ROMs are redistributed with permission from Amstrad. See
[LEGAL.md](LEGAL.md) for details.
