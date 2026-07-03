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
        if (Constants::ignoreErrors) {
            switch (osIndex) {
                case 0:
                case 2:
                    char* cmd = new char[strLen(Constants::allTerminals[osIndex][i]) + strLen(" 2>/dev/null") + 1];
                    appendStr(cmd, Constants::allTerminals[osIndex][i]);
                    appendStr(cmd, " 2>/dev/null");
                    break;
                case 1:
                    char* cmd = new char[strLen(Constants::allTerminals[osIndex][i]) + strLen(" 2>nul") + 1];
                    appendStr(cmd, Constants::allTerminals[osIndex][i]);
                    appendStr(cmd, " 2>nul");
                    break;
            }
        } else {
            char* cmd = strCopy(Constants::allTerminals[osIndex][i]);
        }
        int result = std::system(cmd);
        if (result == 0) {
            Constants::systemTerm = Constants::allTerminals[osIndex][i];
            print("Current terminal: ");
            println(Constants::systemTerm);
            break;
        }
    }

    if (Constants::ignoreErrors) delete[] cmd;
}

void closeTerminal() {
    // close
}