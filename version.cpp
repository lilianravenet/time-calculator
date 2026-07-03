#include "version.h"
#include "display.h"
#include "string_utils.h"
#include "constants.h"

void getOS() {
    Constants::currentOS[0] = '\0';

    #ifdef _WIN32
        appendStr(Constants::currentOS, "win");
        println("Current OS: Windows");
    #elif __linux__
        appendStr(Constants::currentOS, "tux");
        println("Current OS: Linux");
    #elif __APPLE__
        appendStr(Constants::currentOS, "mac");
        println("Current OS: MacOS");
    #endif
}