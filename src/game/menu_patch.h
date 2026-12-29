#pragma once

// what the new rows of the game's menus send when they are chosen, for hooks.cpp to act on
inline constexpr const char* kRecompEvent = "RECOMP";  // open the settings
inline constexpr const char* kQuitEvent = "QUITPC";    // end the program

void InstallMenuPatches();  // before boot
