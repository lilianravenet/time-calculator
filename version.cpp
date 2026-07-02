#include "version.h"
#include "display.h"
#include "string_utils.h"
#include "constants.h"

void getOS() {
    Constants::currentOS[0] = '\0';

    #ifdef _WIN32
        appendStr(Constants::currentOS, "win");
    #elif __linux__
        appendStr(Constants::currentOS, "tux");
    #elif __APPLE__
        appendStr(Constants::currentOS, "mac");
    #endif
}