#include "version.h"
#include "string_utils.h"
#include "constants.h"

void getOS() {
    Constants::currentOS[0] = '\0';

    #ifdef _WIN32
        appendStr(Constants::currentOS, "Windows");
    #elif __linux__
        appendStr(Constants::currentOS, "Linux");
    #elif __APPLE__
        appendStr(Constants::currentOS, "macOS");
    #endif
}