#include "display.h"
#include "string_utils.h"
#include "terminal.h"
#include "time_math.h"
#include "constants.h"

int main(int argc, char* argv[]) {
    openTerminal();
    // [year, month, day, hour, minute, second]
    char* startTime = new char[Constants::BUFFER_SIZE / 2];
    char* stopTime = new char[Constants::BUFFER_SIZE / 2];

    for (int i = 0; i < argc; i++) {
        int j;

        if (strCompare(argv[i], "-b") == 0 || strCompare(argv[i], "--begin") == 0) {
            char* argvArg = argv[i + 1];

            for (j = 0; argvArg[j] != '\0'; j++) {
                startTime[j] = argvArg[j];
            }

            startTime[j] = '\0';

        } else if (strCompare(argv[i], "-e") == 0 || strCompare(argv[i], "--end") == 0) {
            char* argvArg = argv[i + 1];

            for (j = 0; argvArg[j] != '\0'; j++) {
                stopTime[j] = argvArg[j];
            }

            stopTime[j] = '\0';

        } else if (strCompare(argv[i], "-h") == 0 || strCompare(argv[i], "--help") == 0) {
            displayHelp();
        }
    }

    int* startArr = organizeDateTime(parseValue(startTime));
    int* stopArr = organizeDateTime(parseValue(stopTime));

    char* resultDate = calcDate(startArr, stopArr);
    char* resultTime = calcTime(startArr, stopArr);

    char* result = new char[strLen(resultDate) + strLen(resultTime) + 1];
    result[0] = '\0';

    if (!isNull(resultDate, resultTime)) {        
        appendStr(result, resultDate);
        appendStr(result, " ");
        appendStr(result, resultTime);
    } else {
        appendStr(result, "Null");
    }
    
    print("Time diff: ");
    println(result);
    
    delete[] result;

    return 0;
}
