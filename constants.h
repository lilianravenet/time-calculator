#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants {
    inline constexpr int BUFFER_SIZE = 16;
    inline constexpr int daysPerMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    inline const char* tux[] = {
        "alacritty",
        "cool-retro-term",
        "gnome-terminal",
        "kitty",
        "konsole",
        "stterm",
        "tilix",
        "xterm",
        nullptr
    };
    inline const char* windows[] = {
        "cmd.exe",
        "powershell.exe",
        nullptr
    };
    inline const char* macos[] = {
        "iTerm2",
        "Terminal",
        nullptr
    };
    inline const char** allTerminals[] = { tux, windows, macos };
    inline char* currentOS = new char[4];
    inline const char* systemTerm = nullptr;
    inline const bool ignoreErrors = true;
    // [YEAR, MONTH, DAY, HOUR, MINUTE, SECOND]
}

#endif