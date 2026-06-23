#include "time_math.h"
#include "string_utils.h"
#include "constants.h"

char* calcTime(const int arrStart[], const int arrStop[]) {
    int totalSecsStart = arrStart[3] * 3600 + arrStart[4] * 60 + arrStart[5];
    int totalSecsStop = arrStop[3] * 3600 + arrStop[4] * 60 + arrStop[5];

    /* if (totalSecsStart > totalSecsStop) {
        totalSecsStop += (24 * 3600);
    } */

    int diff = totalSecsStop - totalSecsStart;

    int resultHour = diff / 3600;
    int resultMinute = (diff % 3600) / 60;
    int resultSec = diff % 60;

    int results[] = {
        resultHour,
        resultMinute,
        resultSec
    };

    char* formOutput = new char[9];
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

char* calcDate(const int arrStart[], const int arrStop[]) {
    int daysStartYear = 365;
    int daysStopYear = 365;

    if ((arrStart[0] % 4) == 0) {
        daysStartYear = 366;
    }
    if ((arrStop[0] % 4) == 0) {
        daysStopYear = 366;
    }

    int totalDaysStart = arrStart[0] * daysStartYear + arrStart[1] * 31 + arrStart[2];
    int totalDaysStop = arrStop[0] * daysStopYear + arrStop[1] * 31 + arrStop[2];

    int diff = totalDaysStop - totalDaysStart;
}