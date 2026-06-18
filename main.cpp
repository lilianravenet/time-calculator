#include "display.h"
#include "string_utils.h"
#include "time_math.h"
#include "constants.h"
#include <cstring>

int main(int argc, char* argv[]) {
    char* startTime = new char[Constants::BUFFER_SIZE];
    char* stopTime = new char[Constants::BUFFER_SIZE];

    for (int i = 0; i < argc; i++) {
        int j;

        if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--begin") == 0) { // strcmp
            char* argvArg = argv[i + 1];
            for (j = 0; argvArg[j] != '\0'; j++) {
                startTime[j] = argvArg[j];
            }
            startTime[j] = '\0';
        } else if (strcmp(argv[i], "-e") == 0 || strcmp(argv[i], "--end") == 0) { // strcmp
            char* argvArg = argv[i + 1];
            for (j = 0; argvArg[j] != '\0'; j++) {
                stopTime[j] = argvArg[j];
            }
            stopTime[j] = '\0';
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) { // strcmp
            displayHelp();
        }
    }

    int* startArr = parseValue(startTime);
    int* stopArr = parseValue(stopTime);
    char* result = doMath(startArr, stopArr);
    
    print("Time diff: ");
    println(result);
    
    delete[] startTime;
    delete[] stopTime;

    return 0;
}
