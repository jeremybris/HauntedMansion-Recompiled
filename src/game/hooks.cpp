// Hooks for The Haunted Mansion's default.xbe. A strong definition replaces the recompiled function at that address.
#include <chrono>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <string>
#include <thread>

#include "app/app.h"
#include "app/panel.h"
#include "common/mouse.h"
#include "game/menu_patch.h"
#include "core/log.h"
#include "kernel/kernel.h"
#include "kernel/memory.h"
#include "xdk/hle.h"

bool g_hm_skip_intro = true;  // settings.toml: skip_intro

// ---- The developers' options -----------------------------------------------------------------------------------------
// 0x80BA0 (this = the game's framework) reads options from a command line at 0x37BC18, which the console leaves empty:
// level <name>, levelselect, skipintro, nosave, nospirit, showfps, language <x>, resolution <w> <h> and others.
// HM_ARGS in the environment stands in for it, for testing.
constexpr uint32_t kCommandLine = 0x37BC18;

X86_EXTERN_FUNC(__imp__sub_00080BA0);
X86_FUNC(sub_00080BA0) {
    const char* env = std::getenv("HM_ARGS");
    std::string args = env ? env : "";
    if (g_hm_skip_intro && args.find("skipintro") == std::string::npos) args += args.empty() ? "skipintro" : " skipintro";
    if (!args.empty() && args.size() < 200) {
        std::strcpy(reinterpret_cast<char*>(base + kCommandLine), args.c_str());
        LOGR("options: %s", args.c_str());
    }
    __imp__sub_00080BA0(ctx, base);
}

// The logos and the opening movie go with the skipintro option above. Zeke's arrival, HM_ZekIn, which starts a new game,
// does not: 0x7D370 (this = the movie screen; name, flag, second name or 0, flag; ret 16) plays one or two movies to their
// end, and the call that returns to 0x80270 is that one. All it leaves behind is the "menu" group of the object at
// [0x389F68] switched off (0x1AEFC0: group name; ret 4), so that is done here too.
constexpr uint32_t kZekeIntroReturn = 0x80270;
constexpr uint32_t kGroups = 0x389F68;
constexpr uint32_t kMenuName = 0x3139B0;  // "menu"

X86_EXTERN_FUNC(sub_001AEFC0);
X86_EXTERN_FUNC(__imp__sub_0007D370);
X86_FUNC(sub_0007D370) {
    if (!g_hm_skip_intro || kernel::R32(ctx.esp) != kZekeIntroReturn) return __imp__sub_0007D370(ctx, base);
    LOGR("story intro skipped");
    X86Context call = ctx;
    call.ecx = kernel::R32(kGroups);
    call.esp -= 64;
    kernel::W32(call.esp, 0);  // the return address its ret takes
    kernel::W32(call.esp + 4, kMenuName);
    sub_001AEFC0(call, base);
    ctx.eax = 0;
    ctx.esp += 20;
}

// ---- Multisampling ---------------------------------------------------------------------------------------------------
// 0x1178F0 (this = the renderer; adapter, display settings; ret 8) creates the device. Bit 1 of the settings' first byte
// asks for the console's 2x multisampling: frame buffers 960 lines high in memory, which the movie player fills by
// doubling the movie's lines. The port has its own MSAA and frame buffers of the plain size, so the bit is cleared.
X86_EXTERN_FUNC(__imp__sub_001178F0);
X86_FUNC(sub_001178F0) {
    base[kernel::R32(ctx.esp + 8)] &= ~2;
    __imp__sub_001178F0(ctx, base);
}

// ---- Full screen movies ----------------------------------------------------------------------------------------------
// The movie player's update, 0x187140 (this = the player; ret 4), writes a movie's frame straight into the back buffer
// and swaps. The renderer's EndFrame, 0x1181A0 (this = the renderer; swap now; ret 4), then asks for another swap when
// the next frame begins. With the console's multisampling the back buffer stays the same surface over a swap, so that
// one shows the movie's frame again; here the buffers take turns and it would show the cleared one, a black flash after
// every movie frame. While such a movie plays its own swaps are the only ones.
constexpr uint32_t kPlayerFlags = 0x50;   // bit 1: played through a texture, which the renderer draws
constexpr uint32_t kPlayerState = 0x54;   // bit 1: playing
constexpr uint32_t kPlayerBit = 2;
static bool g_movie_frame = false;  // game thread

X86_EXTERN_FUNC(__imp__sub_00187140);
X86_FUNC(sub_00187140) {
    uint32_t player = ctx.ecx;
    g_movie_frame = (kernel::R32(player + kPlayerState) & kPlayerBit) && !(kernel::R32(player + kPlayerFlags) & kPlayerBit);
    __imp__sub_00187140(ctx, base);
}

X86_EXTERN_FUNC(__imp__sub_001181A0);
X86_FUNC(sub_001181A0) {
    if (g_movie_frame && !kernel::R32(ctx.esp + 4)) {
        g_movie_frame = false;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));  // no swap to wait in when no movie frame was due
        ctx.eax = 0;
        ctx.esp += 8;
        return;
    }
    g_movie_frame = false;
    __imp__sub_001181A0(ctx, base);
}

// ---- Widescreen ------------------------------------------------------------------------------------------------------
// 0x9AB20 (this = a camera; vertical field of view, width over height, near, far; ret 16) shapes every camera. The one
// the world is seen through, set at 0x1ACCF8, gets 16:9 for the console's 4:3, which shows more at the sides; what is
// culled follows from the same fields. The status display, the menus and the fades have cameras of their own, which keep
// 4:3 to stay in line with the flat parts drawn over them.
constexpr uint32_t kWorldCameraReturn = 0x1ACCFD;
constexpr float kConsoleAspect = 4.0f / 3.0f;
constexpr float kWideAspect = 16.0f / 9.0f;

X86_EXTERN_FUNC(__imp__sub_0009AB20);
X86_FUNC(sub_0009AB20) {
    float* aspect = reinterpret_cast<float*>(base + ctx.esp + 8);
    if (app::Widescreen() && kernel::R32(ctx.esp) == kWorldCameraReturn && std::fabs(*aspect - kConsoleAspect) < 0.01f) *aspect = kWideAspect;
    __imp__sub_0009AB20(ctx, base);
}

// ---- The port's rows in the menus -------------------------------------------------------------------------------------
// 0x7B750 (this = a button of the menus; 2 arguments; ret 8) runs when one is chosen: it raises the event the button names
// at +0x174, if any, then makes the sound and goes to another page. The rows menu_patch.cpp adds name ones that the
// game has never heard of, so they are taken here.
constexpr uint32_t kButtonEvent = 0x174;

X86_EXTERN_FUNC(__imp__sub_0007B750);
X86_FUNC(sub_0007B750) {
    char* event = reinterpret_cast<char*>(base + ctx.ecx + kButtonEvent);
    const bool settings = std::strncmp(event, kRecompEvent, 8) == 0;
    const bool quit = std::strncmp(event, kQuitEvent, 8) == 0;
    if (!settings && !quit) return __imp__sub_0007B750(ctx, base);
    const char first = event[0];
    event[0] = 0;
    __imp__sub_0007B750(ctx, base);
    event[0] = first;
    if (quit) {
        LOGR("quit from the menu");
        app::Quit();
        return;
    }
    LOGR("Recomp Settings opened from the Options menu");
    app::panel::Open();
}

// ---- In play ---------------------------------------------------------------------------------------------------------
// 0x691D0 (this = the player's input; action; ret 4) gives an action's state. The player's update asks for all of them
// each frame, so a call says the game is in play and not in a menu, a movie or a load.
constexpr uint32_t kActionUse = 0x69;

// For tests: HM_SAVE=<seconds> raises the game's own save event (0x34490, no arguments) that long after play begins.
X86_EXTERN_FUNC(sub_00034490);
static void SaveForTest(X86Context& ctx, uint8_t* base) {
    static const char* env = std::getenv("HM_SAVE");
    if (!env) return;
    static const auto begin = std::chrono::steady_clock::now();
    if (std::chrono::duration<float>(std::chrono::steady_clock::now() - begin).count() < std::atof(env)) return;
    env = nullptr;
    LOGR("save event raised (HM_SAVE)");
    X86Context call = ctx;
    call.esp -= 64;
    kernel::W32(call.esp, 0);  // the return address its ret takes
    sub_00034490(call, base);
}

X86_EXTERN_FUNC(__imp__sub_000691D0);
X86_FUNC(sub_000691D0) {
    if (kernel::R32(ctx.esp + 4) == kActionUse) {
        mouse::Looked();
        SaveForTest(ctx, base);
    }
    __imp__sub_000691D0(ctx, base);
}
