// The port's rows in the game's own menus: Recomp Settings in Options, Quit Game on the title screen and Quit to Desktop
// in the pause menu's Quit.
//
// The menus are text scripts inside mansion.jam: a list of widgets, each naming its place, its neighbours and its
// label. The pieces below are changed as the game reads them, in memory only, and keep their length, since the
// archive's directory holds it: what is added is made up for by leaving out comments and indentation.
#include "game/menu_patch.h"

#include <cstdio>
#include <string>
#include <string_view>
#include <vector>

#include "core/log.h"
#include "kernel/kernel.h"

namespace {

constexpr const char* kArchive = "mansion.jam";
// all of the USA release, the only one the port runs
constexpr uint64_t kOptionsAt = 0x886020;  // the script of the Options menu
constexpr uint32_t kOptionsSize = 5313;
constexpr uint64_t kTitleAt = 0x885020;  // the title screen's menu
constexpr uint32_t kTitleSize = 1132;
constexpr uint64_t kQuitAt = 0x884020;  // the question under Pause > Quit
constexpr uint32_t kQuitSize = 2080;
constexpr uint64_t kLabelsAt = 0x870020;  // the English texts, every letter written as 0x.. and a space
constexpr uint32_t kLabelsSize = 9242;

bool Replace(std::string& text, std::string_view from, std::string_view to) {
    const size_t at = text.find(from);
    if (at == std::string::npos || text.find(from, at + 1) != std::string::npos) return false;  // it must be the only one
    text.replace(at, from.size(), to);
    return true;
}

// without indentation, blank lines and lines that are comments
std::string Tight(const std::string& text) {
    std::string out;
    for (size_t at = 0; at < text.size();) {
        size_t end = text.find('\n', at);
        end = end == std::string::npos ? text.size() : end + 1;
        size_t first = text.find_first_not_of(" \t\r\n", at);
        if (first != std::string::npos && first < end && text.compare(first, 2, "//") != 0) out.append(text, first, end - first);
        at = end;
    }
    return out;
}

bool Store(std::string text, std::vector<uint8_t>& data, const char* what) {
    if (text.size() > data.size()) {
        LOGE("menu: %s does not fit, %zu bytes for %zu", what, text.size(), data.size());
        return false;
    }
    text.resize(data.size(), ' ');
    data.assign(text.begin(), text.end());
    return true;
}

// The row goes above Controls, where the script says a stereo switch once was. Its label is that switch's.
bool ChangeOptions(std::vector<uint8_t>& data) {
    std::string text = Tight({data.begin(), data.end()});
    const std::string row = std::string("\"CPushBtn\" \"RECOMP\"\r\n{\r\n"
                                        "Parent \"BGPAUSE\" \"Options\"\r\n"
                                        "Style \"Button\" \"\"\r\n"
                                        "Rectangle 0.0 65.0 256.0 105.0\r\n"
                                        "North \"OMCREDIT\" \"Options\"\r\n"
                                        "South \"OMCTRLOP\" \"Options\"\r\n"
                                        "StringAsset \"DEMO\" \"\" \"STEREO\" \"\"\r\n"
                                        "CertEvent \"") + kRecompEvent + "\"\r\n}\r\n";
    const bool found = Replace(text, "Widget[22]", "Widget[23]") &&
                       Replace(text, "North \"OMCREDIT\" \"Options\"", "North \"RECOMP\" \"Options\"") &&
                       Replace(text, "South \"OMCTRLOP\" \"\"", "South \"RECOMP\" \"\"") &&
                       Replace(text, "\"PushBtn\" \"OMCTRLOP\"", row + "\"PushBtn\" \"OMCTRLOP\"");
    if (!found) LOGE("menu: the Options script is not the one expected");
    return found && Store(std::move(text), data, "the Options script");
}

// Under Enter and Options on the title screen: Quit Game, a text the game has. There is nothing to lose there, so it does
// not ask.
bool ChangeTitle(std::vector<uint8_t>& data) {
    std::string text = Tight({data.begin(), data.end()});
    const std::string row = std::string("\"CPushBtn\" \"MMQUIT\"\r\n{\r\n"
                                        "Style \"Button\" \"\"\r\n"
                                        "North \"MMOPTS\" \"MainMenu\"\r\n"
                                        "South \"MMNEWGM\" \"MainMenu\"\r\n"
                                        "Parent \"MAINMENU\" \"MainMenu\"\r\n"
                                        "Rectangle 220.0 420.0 430.0 460.0\r\n"
                                        "StringAsset \"DEMO\" \"\" \"QUIT\" \"\"\r\n"
                                        "CertEvent \"") + kQuitEvent + "\"\r\n}\r\n";
    const bool found = Replace(text, "Widget[5]", "Widget[6]") &&
                       Replace(text, "North \"MMOPTS\" \"MainMenu\"", "North \"MMQUIT\" \"MainMenu\"") &&
                       Replace(text, "South \"MMNEWGM\"\"MainMenu\"", "South \"MMQUIT\" \"MainMenu\"") &&
                       Replace(text, "\"Screen\" \"Dummy\"", row + "\"Screen\" \"Dummy\"");
    if (!found) LOGE("menu: the title menu's script is not the one expected");
    std::erase(text, '\r');  // it is a short script with little to leave out
    return found && Store(std::move(text), data, "the title menu's script");
}

// Pause > Quit warns that unsaved progress is lost and asks: Yes goes to the title screen, No back. Quit to Desktop goes
// between the two, its label that of the stereo switch's other half.
bool ChangeQuit(std::vector<uint8_t>& data) {
    std::string text = Tight({data.begin(), data.end()});
    const std::string row = std::string("\"CPushBtn\" \"DESKTOP\"\r\n{\r\n"
                                        "Parent \"BGPause\" \"Quit\"\r\n"
                                        "Style \"Button\" \"\"\r\n"
                                        "Rectangle 0.0 216.0 640.0 256.0\r\n"
                                        "North \"PMEXITGM\" \"Quit\"\r\n"
                                        "South \"Back\" \"Quit\"\r\n"
                                        "StringAsset \"DEMO\" \"\" \"MONO\" \"\"\r\n"
                                        "CertEvent \"") + kQuitEvent + "\"\r\n}\r\n";
    const bool found = Replace(text, "Widget[10]", "Widget[11]") &&
                       Replace(text, "South \"Back\" \"Quit\"", "South \"DESKTOP\" \"Quit\"") &&
                       Replace(text, "North \"PMEXITGM\" \"Quit\"", "North \"DESKTOP\" \"Quit\"") &&
                       Replace(text, "Rectangle 0.0 216.0 640.0 256.0", "Rectangle 0.0 256.0 640.0 296.0") &&
                       Replace(text, "ConstrainNorthToSouth \"PMEXITGM\"", "ConstrainNorthToSouth \"DESKTOP\"") &&
                       Replace(text, "ConstrainEastToEast \"PMEXITGM\"", "ConstrainEastToEast \"DESKTOP\"") &&
                       Replace(text, "\"PushBtn\" \"Back\"", row + "\"PushBtn\" \"Back\"");
    if (!found) LOGE("menu: the Quit script is not the one expected");
    return found && Store(std::move(text), data, "the Quit script");
}

// a text as the list writes it, its end included
std::string Letters(std::string_view label) {
    std::string out;
    char hex[8];
    for (size_t i = 0; i <= label.size(); i++) {
        std::snprintf(hex, sizeof(hex), "0x%02X ", i < label.size() ? label[i] : 0);
        out += hex;
    }
    return out;
}

bool ChangeLabels(std::vector<uint8_t>& data) {
    std::string text = Tight({data.begin(), data.end()});
    // the count is of letters in all, the ends of the texts included: two of 16 for the 7 of "Stereo" and the 5 of "Mono"
    const bool found = Replace(text, "[  1240  ]", "[  1260  ]") &&
                       Replace(text, "0x53 0x74 0x65 0x72 0x65 0x6F 0x00", Letters("Recomp Settings")) &&
                       Replace(text, "0x4D 0x6F 0x6E 0x6F 0x00", Letters("Quit to Desktop"));
    if (!found) LOGE("menu: the list of texts is not the one expected");
    return found && Store(std::move(text), data, "the list of texts");
}

}  // namespace

void InstallMenuPatches() {
    kernel::PatchGameRange(kArchive, kOptionsAt, kOptionsSize, ChangeOptions);
    kernel::PatchGameRange(kArchive, kTitleAt, kTitleSize, ChangeTitle);
    kernel::PatchGameRange(kArchive, kQuitAt, kQuitSize, ChangeQuit);
    kernel::PatchGameRange(kArchive, kLabelsAt, kLabelsSize, ChangeLabels);
}
