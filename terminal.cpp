#include "terminal.h"
#include "display.h"
#include "string_utils.h"
#include "version.h"
#include "constants.h"

void openTerminal() {
    getOS();

    int osNumber;
    if (Constants::currentOS == "tux") osNumber = 0;
    else if (Constants::currentOS == "win") osNumber = 1;
    else if (Constants::currentOS == "mac") osNumber = 2;
    else return;

    for (int i = 0; Constants::allTerminals[osNumber][i] != NULL; i++) {
        std::system(Constants::allTerminals[osNumber][i]);
    }
}