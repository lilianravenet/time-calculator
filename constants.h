#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants {
    constexpr int BUFFER_SIZE = 16;
    constexpr int daysPerMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    char* currentOS = "default"; // 8 slots
    const char* linux[] = {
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
    const char* windows[] = {
        "cmd.exe",
        nullptr
    };
    const char* macos[] = {
        "iTerm2",
        "Terminal",
        nullptr
    };
    const char** allTerminals[] = { linux, windows, macos };
    // [YEAR, MONTH, DAY, HOUR, MINUTE, SECOND]
}

#endif