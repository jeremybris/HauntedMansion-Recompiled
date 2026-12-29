DISNEY'S THE HAUNTED MANSION (XBOX) - RECOMPILED, LINUX BUILD
An unofficial native Linux port of the original Xbox version of Disney's The Haunted Mansion.

This download contains NO game code and NO game data. You need your own copy of the game:
a disc image (.iso) of Disney's The Haunted Mansion (USA) for the original Xbox, made from your own disc.
Not affiliated with or endorsed by Disney, TDK Mediactive, High Voltage Software or Microsoft.


HOW TO START

1. Extract the whole archive into a folder you can write to:  tar -xf HauntedMansion-*-Linux-x64.tar.xz
2. Copy your disc image (.iso) into the "assets" folder.
3. Start HauntedMansion (from a terminal: ./HauntedMansion).

The FIRST start translates the game's code from your disc image for your PC. A progress window
shows while it works; it takes a few minutes and happens only once.

To use a disc image where it is, without copying it:  ./HauntedMansion --game "/path/HauntedMansion.iso"

If you have the AppImage instead: make it executable (chmod +x), put your disc image into a folder named
"assets" beside it, and start it. It needs FUSE; without it, start it with --appimage-extract-and-run.


REQUIREMENTS

A 64-bit x86 Linux with glibc 2.35 or newer (Ubuntu 22.04, Debian 12, Fedora 36, SteamOS 3 and later).
A graphics card and driver with Vulkan 1.3. X11 or Wayland. About 4 GB of free space including your
disc image.

If the archive has no "compiler/llvm" folder, the first start needs Clang and LLD from your system:
  Ubuntu / Debian:  sudo apt install clang lld
  Fedora:           sudo dnf install clang lld
  Arch:             sudo pacman -S clang lld


SETTINGS AND CONTROLS

Options > Recomp Settings, on the title screen or when paused, opens the port's
settings: resolution, widescreen and the rest. F10 opens them anywhere.
Quit Game on the title screen closes the game, and so does Quit > Quit to Desktop
when paused.
The keyboard and mouse controls are listed in README.md on the project's page.


WHERE THINGS ARE

Beside the program; for the AppImage in ~/.local/share/HauntedMansion (or $XDG_DATA_HOME/HauntedMansion):

  hdd/E/UDATA/544d000d/ .. your saves
  settings.toml .......... your settings
  logs/ .................. a numbered log of each run
  shadercache/ ........... compiled shaders (safe to delete); the AppImage's are in cache/shaders
  HauntedMansion.so ......... the game's code, translated on your PC at the first start; the AppImage's is in build/

In the plain folder, keep HauntedMansion, libdxcompiler.so and the compiler and assets folders together.
Saves are the same files as the Windows build's: copy "hdd" across to carry on.
Under RecompLauncher (recomplauncher.com) these are in the "recompdata" folder instead, and the
launcher asks for your disc image, so nothing goes in "assets".


KNOWN ISSUES

This build is little tested. It has run the title screen and one room on a hidden display, with Vulkan
drawn by the processor: not yet on a real graphics card, desktop or Steam Deck, or with a controller.
The time shown on a save is universal time, not local time.

To report a problem, describe where you were and attach the newest log in "logs":
https://github.com/jeremybris/HauntedMansion-Recompiled/issues


CREDITS AND LICENCES

Built on Xbox XBE Recomp by TGP482 (MIT): https://github.com/TGP482/XboxXBE-Recomp
The libraries built into the program are listed in compiler/THIRD_PARTY.txt. When the compiler
folder holds Clang and LLD, they are from the LLVM project (compiler/llvm/LLVM-LICENSE.txt).
The licences of the libraries they load are in compiler/llvm/licenses.
libdxcompiler.so is Microsoft's DirectX Shader Compiler. The AppImage starts with the AppImage
project's runtime (MIT): https://github.com/AppImage/type2-runtime This port's own code is MIT licensed
(LICENSE.txt). The game belongs to its owners.
