# MNSG Camera Snap

A mod for **Mystical Ninja Starring Goemon: Recompiled** that snaps the orbit camera to behind the player when holding the **R button**.

## Features

- **Camera Snap**: Hold **R** at any time to instantly snap the camera to face the back of the player character, giving you a clean, centered view of where you're headed.

## How It Works

This mod patches the game's camera orbit function (`func_801D7C20`). When the R trigger is held, it overrides the camera's tracked angle with the player's current facing angle, effectively snapping the view to directly behind the player. Releasing R returns normal camera control.

## Installation

### Step 1: Get the Recompiled Client
1. Download the latest Mystical Ninja Starring Goemon: Recompiled client from https://github.com/klorfmorf/Goemon64Recomp/releases

### Step 2: Get the Mod File
1. Download the latest `mnsg_camera_snap.nrm` file from the [releases](../../releases)

### Step 3: Install the Mod
1. Place `mnsg_camera_snap.nrm` in your Mystical Ninja Starring Goemon: Recompiled mods folder:
   - **Windows**: `%LOCALAPPDATA%\Goemon64Recompiled\mods`
2. Launch the game and enable the mod in the mod management menu

## Building from Source

### Prerequisites

You will need:
- **clang 18.1.8** (LLVM 19+ does not support MIPS correctly)
  - **Windows**: Install via [Chocolatey](https://chocolatey.org/) with `choco install llvm --version 18.1.8`, or download the [18.1.8 release](https://github.com/llvm/llvm-project/releases/tag/llvmorg-18.1.8) directly
  - **Linux**: Install `clang` and `lld` via your distro's package manager
  - **MacOS**: Install via Homebrew (`brew install llvm`). Apple clang will **not** work as MIPS target support is required
- **make**
  - **Windows**: `choco install make`
  - **Linux / MacOS**: Available via your package manager or Homebrew
- **RecompModTool** from the [N64Recomp releases](https://github.com/N64Recomp/N64Recomp/releases)
- **zip** utility (Linux / MacOS only)

> **Note (MacOS)**: You may need to set the `CC` and `LD` environment variables to point to your LLVM `clang` and `ld.lld` binaries explicitly.

### Build Steps

1. Build the mod code:
   ```
   make
   ```
2. Package the mod using `RecompModTool`:
   ```
   RecompModTool.exe mod.toml <output_dir>
   ```
   This produces `mnsg_camera_snap.nrm` in the specified output directory.

   Example (installing directly to the mods folder on Windows):
   ```
   .\RecompModTool.exe .\mod.toml %LOCALAPPDATA%\Goemon64Recompiled\mods
   ```

## Credits

- **Killklli** — Mod author
- Built using [N64Recomp](https://github.com/N64Recomp/N64Recomp) and [Goemon64Recomp](https://github.com/klorfmorf/Goemon64Recomp)
