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
        char* cmd;

        if (Constants::ignoreErrors) {
            const char* suffix = (osIndex == 1) ? " 2>nul" : " 2>/dev/null";
            int size = strLen(Constants::allTerminals[osIndex][i]) + strLen(suffix) + 1;

            cmd = new char[size];
            cmd[0] = '\0';

            appendStr(cmd, Constants::allTerminals[osIndex][i]);
            appendStr(cmd, suffix);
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

        delete[] cmd;
    }
}

void closeTerminal(const int pid, const int osNumber) {
    char* cmd;

    const char* kill = (osNumber == 1) ? "taskkill /F /PID " : "kill -9 ";
    int size = strLen(kill) + strLen(intToStr(pid)) + 1;
    
    cmd = new char[size];
    cmd[0] = '\0';

    appendStr(cmd, kill);
    appendStr(cmd, intToStr(pid));

    std::system(cmd);
    delete[] cmd;
}