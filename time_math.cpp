#include "time_math.h"
#include "string_utils.h"
#include "constants.h"

char* doMath(const int arrStart[], const int arrStop[]) {
    int totalSecsStart = arrStart[0] * 3600 + arrStart[1] * 60 + arrStart[2];
    int totalSecsStop = arrStop[0] * 3600 + arrStop[1] * 60 + arrStop[2];

    if (totalSecsStart > totalSecsStop) {
        totalSecsStop += ( 24 * 3600 );
    }

    int diff = totalSecsStop - totalSecsStart;

    int resultHour = diff / 3600;
    int resultMinute = (diff % 3600) / 60;
    int resultSec = diff % 60;

    int results[] = {
        resultHour,
        resultMinute,
        resultSec
    };

    char* formOutput = new char[Constants::BUFFER_SIZE];
    formOutput[0] = '\0';

    for (int i = 0; i < 3; i++) {
        if (results[i] < 10) {
            appendStr(formOutput, "0");
        }

        appendStr(formOutput, intToStr(results[i]));
        
        if (i <= 1) {
            appendStr(formOutput, ":");
        }
    }

    return formOutput;
}