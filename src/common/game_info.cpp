#include <string>

#include "app/app.h"
#include "app/panel.h"
#include "common/mouse.h"
#include "game/menu_patch.h"
#include "kernel/kernel.h"

extern bool g_hm_skip_intro;                    // src/game/hooks.cpp
void HmPadInput(int port, input::Pad& pad);  // pad_input.cpp: keyboard and scripted pad

static bool Message(void* hwnd, uint32_t msg, uintptr_t wp, intptr_t lp, intptr_t* result) {
    return app::panel::Message(hwnd, msg, wp, lp, result) || mouse::Message(msg, lp, result);
}

static void DisplayRows() {
    static const char* const kNames[] = {"AUTOMATIC", "ON", "OFF"};
    if (int step = app::panel::OptionRow("WIDESCREEN", kNames[app::g_widescreen < 3 ? app::g_widescreen : 0])) {
        app::g_widescreen = uint32_t(app::panel::Wrap(int(app::g_widescreen), step, 3));
        app::Save();
    }
}

static void FlagRow(const char* label, bool& flag) {
    if (!app::panel::OptionRow(label, flag ? "ON" : "OFF")) return;
    flag = !flag;
    app::Save();
}

static void GameRows() {
    app::panel::Section("GAME");
    const std::string speed = std::to_string(mouse::sensitivity) + "%";
    if (int step = app::panel::OptionRow("MOUSE SENSITIVITY", speed.c_str())) {
        mouse::sensitivity = uint32_t(app::panel::StepRange(int(mouse::sensitivity), 10, 400, 10, step));
        app::Save();
    }
    FlagRow("INVERT MOUSE", mouse::invert_y);
    FlagRow("SKIP INTRO VIDEOS", g_hm_skip_intro);
}

static void RestoreGameRows() {
    mouse::sensitivity = 100;
    mouse::invert_y = false;
    g_hm_skip_intro = true;
}

static void Init() {
    app::panel::SetColors({
        .background = {0.04f, 0.03f, 0.08f, 0.96f},
        .border = {0.45f, 0.36f, 0.62f, 0.90f},
        .line = {0.45f, 0.36f, 0.62f, 0.45f},
        .text = {0.62f, 0.86f, 0.58f, 1.0f},
        .heading = {0.90f, 0.86f, 0.96f, 1.0f},
        .selected = {0.27f, 0.20f, 0.42f, 1.0f},
        .tab = {0.10f, 0.08f, 0.17f, 1.0f},
        .tab_hovered = {0.20f, 0.16f, 0.32f, 1.0f},
        .button = {0.13f, 0.10f, 0.22f, 1.0f},
        .button_hovered = {0.34f, 0.27f, 0.50f, 1.0f},
    });
    app::panel::AddRows({"RESOLUTION", DisplayRows, [] { app::g_widescreen = 0; }});
    app::panel::AddRows({"AUDIO MODE", GameRows, RestoreGameRows});
    InstallMenuPatches();
}

// what the runtime asks of the game; strings must be set, hooks may stay null
const app::GameInfo app::kGame = {
    .title = L"The Haunted Mansion",       // window and splash
    .short_title = L"Haunted Mansion",     // message boxes
    .name = L"HauntedMansion",             // window classes, crash dumps, handover event
    .log = "hauntedmansion",               // log file prefix
    .settings = "settings.toml",           // settings file beside the exe
    .splash = L"splash",                   // optional splash.png or splash.bmp beside the exe
    .missing = L"Put the game in the assets folder: its disc image (.iso), or default.xbe with its folders beside it.",
    .images = {{"default.xbe", "HauntedMansion"}},  // each recompiled xbe and its exe, for title launches
    .options = {{"skip_intro", &g_hm_skip_intro, nullptr},  // game settings kept in the settings file
                {"widescreen", nullptr, &app::g_widescreen},
                {"mouse_sensitivity", nullptr, &mouse::sensitivity},
                {"mouse_invert_y", &mouse::invert_y, nullptr}},
    .load = nullptr,
    .save = nullptr,
    .init = Init,                          // after the settings load, before the window and boot
    .loaded = nullptr,
    .window = mouse::Start,                // the game window is up
    .message = Message,                    // window messages first; true takes one
    .ui = app::panel::Draw,                // ImGui drawing each frame, the settings panel on F10
    .pad = HmPadInput,                     // keyboard as port 0, scripted pad (pad_input.cpp)
    .rumble = nullptr,
    .max_fps = 60,                         // to be checked against the game's own timing
};
