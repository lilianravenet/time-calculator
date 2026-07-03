#include "terminal.h"
#include "display.h"
#include "string_utils.h"
#include "version.h"
#include "constants.h"

void openTerminal() {
    getOS();

    int osIndex;
    if (strCompare(Constants::currentOS, "tux") == 0) osIndex = 0;
    else if (strCompare(Constants::currentOS, "win") == 0) osIndex = 1;
    else if (strCompare(Constants::currentOS, "mac") == 0) osIndex = 2;
    else return;

    for (int i = 0; Constants::allTerminals[osIndex][i] != NULL; i++) {
        int result = std::system(Constants::allTerminals[osIndex][i]);
        if (result == 0) break;
    }
}