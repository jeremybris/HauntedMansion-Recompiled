# Disney's The Haunted Mansion - XBE Recomp

An unofficial native Windows and Linux port of the original Xbox version of Disney's The Haunted Mansion (USA), with extended graphics options, widescreen, and keyboard and mouse controls.

This port was created using the [Xbox XBE Recomp](https://github.com/TGP482/XboxXBE-Recomp) tool.

<a href="https://recomplauncher.com"><picture><source media="(prefers-color-scheme: dark)" srcset="https://recomplauncher.com/assets/press/launcher/badge-light.svg"><img alt="Get it on RecompLauncher" src="https://recomplauncher.com/assets/press/launcher/badge-dark.svg" height="48"></picture></a>

> [!NOTE]
> This project does not include any game assets. You must provide the files from your own legally acquired copy of the game to install or build.

## Installation

Download the latest version from [Releases](https://github.com/jeremybris/HauntedMansion-Recompiled/releases), or build it yourself, see [Building](#building).

- Extract the whole archive into a folder of its own.
- Put your copy of the USA release in the `assets` folder beside the program. This can be a disc image (`.iso`), or the extracted files. Other releases are not supported.
- Run `HauntedMansion.exe`, or `./HauntedMansion` on Linux. The first start compiles the game's code from your copy, which takes a few minutes and only happens once.
  - On Linux there is also an AppImage: make it executable, and put your copy in an `assets` folder beside it. It keeps its saves and settings in `~/.local/share/HauntedMansion`.
- Options > Recomp Settings, on the title screen or when paused, opens the port's settings: resolution, widescreen and the rest. F10 opens them anywhere. B, Esc or F10 closes them.
  - Controller: D-pad or left stick to move and change, A for the next value, B to go back. A new monitor, display mode or resolution waits for X or the Apply button. Everything else applies at once.
- Quit Game on the title screen closes the game. When paused, Quit asks first: Yes goes to the title screen, Quit to Desktop closes the game.

To use a disc image where it is, instead of the `assets` folder, start the game with `--game`: `HauntedMansion.exe --game "D:\Games\Haunted Mansion.iso"`.

### With RecompLauncher

Each release carries a `recomplauncher.json`, so [RecompLauncher](https://recomplauncher.com) can ask for your disc image, compile the game's code and show the port's settings on the game's page. Everything the game writes then goes into the launcher's `recompdata` folder.

## Features

### Display
- **Monitor** - Picks the monitor the game shows on, for Fullscreen and Borderless (and where Windowed opens). Lists every connected monitor by its Windows number and desktop resolution.
- **Display Mode** - Switch between Fullscreen, Borderless (the default, at the desktop's resolution) and Windowed. Fullscreen and Borderless hide the mouse cursor. In Recomp Settings it shows while you move the mouse.
- **Resolution** - Defaults to your desktop resolution, replacing the original 640x480 resolution.
- **Render Resolution** - Renders the game at 20% to 200% of the output resolution, allowing supersampling or downscaling independent of the window size.
- **V-Sync** - Reduces screen tearing.
- **HDR Output** - Enables HDR10 output on displays with Windows HDR turned on, detected automatically. Highlights extend up to the display's peak brightness.
- **Shader Cache** - Compiled shaders are kept in `shadercache`, so an effect can only stutter the first time it is ever drawn. The folder can be deleted, it fills again.
- **Max Frame Rate** - 30, 60 (the default), 120, 180 or 240. The game itself is kept at 60 or below; above that, the port draws extra pictures between two of its frames. Rates above 60 have not been tested with this game.
- **Colour Blind Mode** - Adjusts the colours for Protanopia, Deuteranopia or Tritanopia.

### Graphics
- **Renderer** - Choose between DirectX 12, DirectX 11 and Vulkan. Linux always uses Vulkan.
- **Multisample Antialiasing (MSAA)** - Enables 2x, 4x or 8x MSAA to smooth jagged edges while preserving a sharp image.
- **Anisotropic Filtering** - Off, 2x, 4x, 8x or 16x: keeps floors and walls sharp at a slant and stops distant textures from sparkling. The game's textures have no smaller versions for this to read, so the port makes them while a level is chosen. Off draws them as the Xbox did. Menus and text are not touched.

### Textures
- **Texture Replacement** - Replaces the game's textures with the .dds or .png images in the textures\replacement folder beside the exe.
- **Texture Dumping** - Saves every texture the game uses into the textures\dumps folder beside the exe.
- **Dump Format** - Choose between PNG or DDS, which keeps the original compression and mipmaps.

### Keyboard and Mouse
The mouse works as the right stick, pushed as far as the mouse is quick.

| In play | | In menus | |
|---|---|---|---|
| W A S D | Move | Arrows, W A S D | Move |
| Mouse, I J K L | Camera | Enter, Space, E | Select (A) |
| Left button | Hold to charge the lantern, let go to fire (RT) | Esc, Backspace | Back (B) |
| Right button, left Ctrl | Dodge (LT) | Q / R | X / Y |
| Space | Jump (A) | P | START |
| Left Shift | Run (B) | Tab | BACK |
| E | Use, light switches (X) | | |
| Q, middle button | Raise the lantern (Y) | | |
| 1 / 3 | Swing the camera (BLACK / WHITE) | | |
| F, H | Madame Leota's hint (D-pad up) | | |
| Tab | Show the status display (BACK) | | |
| Esc, P | Pause (START) | | |

Mouse sensitivity and Invert Mouse are in Recomp Settings. The game's own Invert Look, in Options > Controls, applies on top.

### Game
- **Widescreen** - Automatic, On or Off. The original has no 16:9 mode: the port widens the camera the world is seen through, so more shows at the sides. The status display, menus and movies stay as they were drawn, so they are stretched to the wide picture. Automatic turns it on when the resolution is wide.
- **Skip Intro Videos** - Leaves out the logo movies, the opening movie and Zeke's arrival when a new game starts (on by default).

### Controller
Supports Xbox, PlayStation and Switch controllers through the SDK. No controller has been tried with this game yet.

### General
- **Pause On Focus Loss** - Pauses the game and its sound while the window is in the background or minimized.
- **Audio Mode** - Plays in 5.1 surround, stereo or mono, picked automatically by default.

### Miscellaneous
- **Boot Splash** - Place a `splash.png` (or `.bmp`) beside the exe to display a splash screen at launch.

## System Requirements

### Minimum
- **OS**
  - Windows 10 64-bit, or 64-bit x86 Linux with glibc 2.35 or newer (Ubuntu 22.04, Debian 12, SteamOS 3)
- **GPU** with support for Direct3D 12, Direct3D 11 or Vulkan 1.3 (Vulkan 1.3 on Linux)

## Building

These steps are for Windows, see [Building on Linux](#building-on-linux) for the other.

### 1. Clone the Repository
Clone this repository using [Git](https://git-scm.com/).

### 2. Add the Required Game Files
Place your extracted game data files in the `assets` folder. `default.xbe` must be there, with the game's folders beside it.

### 3. Install Dependencies
Install Visual Studio 2022 with **Desktop development with C++**, **C++ Clang tools for Windows** and **C++ CMake tools for Windows** (`build.bat` offers to add the last two).

### 4. Build the Project
Run `build.bat`. The first build recompiles the game and takes a while. The exe is written to `out\build\release`.

### 5. Pack a Release
Run `release.bat v0.1.0` with the release's version (needs [7-Zip](https://www.7-zip.org)). It writes `HauntedMansion-v0.1.0-Windows-x64.zip`, with `recomplauncher.json` beside the exe and no game code.

### Building on Linux
Built this way on Ubuntu 22.04 with Clang 15.

1. Install the tools and the packages SDL builds against. On Ubuntu or Debian (CMake must be 3.25 or newer):
   ```sh
   sudo apt install clang lld cmake ninja-build git python3 pkg-config libx11-dev libxext-dev libxrandr-dev \
     libxcursor-dev libxi-dev libxfixes-dev libxss-dev libxkbcommon-dev libxtst-dev libwayland-dev \
     wayland-protocols libegl-dev libgl-dev libgles-dev libdrm-dev libgbm-dev libdecor-0-dev libasound2-dev \
     libpulse-dev libpipewire-0.3-dev libdbus-1-dev libudev-dev
   ```
2. Run `HM_ISO="<your image>.iso" tools/build.sh`. It takes `default.xbe` from your disc image and writes `HauntedMansion`, `libdxcompiler.so` and `compiler` to `out/build/linux-release`.
3. Start `out/build/linux-release/HauntedMansion --game "<your image>.iso"`. The first start compiles the game's code.

`tools/package-linux.sh v0.1.0 --llvm /usr/lib/llvm-15` packs a release with that Clang and LLD in it. A build runs on systems with the glibc of the one it was built on or newer, so releases are built on Ubuntu 22.04. `tools/package-appimage.sh HauntedMansion-v0.1.0-Linux-x64.tar.xz` then makes the AppImage of it (needs `squashfs-tools`).

## Status

Checked with scripted input on Direct3D 12: the title screen, the slot list, a new game up to the first hallway, pausing, and all 27 rooms, each started on its own for about 20 seconds. A save written by the game's own save event and loaded again after a restart; the event was raised by a test switch (`HM_SAVE`), not by reaching a save point. The logo movies and the opening movie draw. Sound reaches Windows. Mouse look, widescreen in a 1280x720 window, and the settings panel, opened with F10 and from both Options menus, with a resolution and widescreen change applied from the pause menu. Direct3D 11 and Vulkan: one room each. Anisotropic filtering on all three. Quit Game on the title screen and Quit to Desktop when paused.

The Windows release archive was unpacked into a new folder, compiled the game's code from a disc image and ran to the slot list. The Linux archive did the same on Ubuntu under WSL and ran the title screen and one room, on a hidden display with Vulkan drawn by the processor. It has not run on a real graphics card, desktop or Steam Deck.

The setup step and Play were run with the arguments and environment RecompLauncher gives them, on Windows and from an unpacked AppImage on Ubuntu under WSL, but not from the launcher itself.

Not checked yet: any longer play, finishing a room, moving from one room to the next, bosses, the ending, saving at a save point, a real controller and rumble, real key presses, frame rates above 60, the RecompLauncher app itself, and Linux sound and input.

Known: the time shown on a save is universal time, not local time.

## Testing tools

The Windows test tools run copies of the build in `out\sweep`, and need your disc image at `out\build\release\assets\HauntedMansion.iso`.

- `tools\test.sh <name> <seconds,...> [level] [input script]` builds, runs a separate copy, and saves frames to `analysis\`. See the notes at its top.
- `WINDOW=1` with `test.sh` pictures the window itself, with the Recomp Settings panel. `SLOT=n` runs in a copy of its own.
- `bash tools/levels.sh 3 foyer attic lab` starts several rooms side by side.
- `tools\live.py` finds which recompiled functions write an address, `tools\calls.sh` which ones call a function.
- `tools\cursor.ps1 -Mode borderless -At 5,8` reports the window's place and whether the mouse cursor shows. It covers the screen while it runs.
- `HM_ARGS` in the environment gives the game its developers' options: `level <room>`, `skipintro`, `nosave`, `showfps`.
- `HM_SAVE=<seconds>` raises the game's own save event that long after play begins.
- Do not run `tools\symbols.bat` again: `config/game.toml` has been completed by hand since.

## Credits

- [Xbox XBE Recomp](https://github.com/TGP482/XboxXBE-Recomp), the recompiler and runtime this is built on.
- [XenonRecomp](https://github.com/hedge-dev/XenonRecomp) for the overridable function layout and instruction hooks.
- [Zydis](https://github.com/zyantific/zydis) for decoding x86 instructions, [toml++](https://github.com/marzer/tomlplusplus) for the configs, [Dear ImGui](https://github.com/ocornut/imgui) for the settings overlay and [SDL](https://github.com/libsdl-org/SDL) for the window, input and controllers.

## Licence

MIT, see [LICENSE](LICENSE). The SDK in `sdk/` has its own MIT licence, [sdk/LICENSE](sdk/LICENSE), and the libraries it uses are listed in [sdk/THIRD_PARTY.txt](sdk/THIRD_PARTY.txt). None of this covers the game, which belongs to its owners.
