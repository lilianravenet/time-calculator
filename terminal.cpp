#include "terminal.h"
#include "display.h"
#include "string_utils.h"
#include "version.h"
#include "constants.h"

void openTerminal() {
    getOS();

    int osNumber = 1;
    if (Constants::currentOS == "tux") {
        osNumber = 0;
    } else if (Constants::currentOS == "win") {
        osNumber = 1;
    } else if (Constants::currentOS == "mac") {
        osNumber = 2;
    }

    int numLists = sizeof(Constants::allTerminals) / sizeof(Constants::allTerminals[0]);

    int linuxCounter = 0;
    int windowsCounter = 0;
    int macosCounter = 0;

    for (int i = 0; i < numLists; i++) {
        int count = 0;

        while (Constants::allTerminals[i][count] != NULL) {
            count++;
        }

        switch (i) {
            case 0:
                linuxCounter = count;
                break;
            case 1:
                windowsCounter = count;
                break;
            case 2:
                macosCounter = count;
                break;
        }
    }

    int* correctCounter;
    switch (osNumber) {
        case 0:
            correctCounter = &linuxCounter;
            break;
        case 1:
            correctCounter = &windowsCounter;
            break;
        case 2:
            correctCounter = &macosCounter;
            break;
        default:
            correctCounter = 0;
    }

    for (int i = 0; i < *correctCounter; i++) {
        const char* cmd = Constants::allTerminals[osNumber][i];
        std::system(cmd);
    }
}