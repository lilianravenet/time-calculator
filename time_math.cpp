#include "time_math.h"
#include "string_utils.h"
#include "constants.h"

bool isLeapYear(const int year) {
    if ((year % 4) == 0 || (year % 400) == 0) {
        if ((year % 100) == 0) {
            return false;
        }
        return true;
    }
    return false;
}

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
    int* daysPerMonth = [
        31, // Jan
        28, // Feb
        31, // March
        30, // Apr
        31, // May
        30, // June
        31, // July
        31, // Aug
        30, // Sept
        31, // Oct
        30, // Nov
        31  // Dec
    ];

    int daysStartYear = 365;
    int daysStopYear = 365;

    if (isLeapYear(arrStart[0])) {
        daysStartYear = 366;
        daysPerMonth[1] = 29;
    }
    if (isLeapYear(arrStop[0])) {
        daysStopYear = 366;
        daysPerMonth[1] = 29;
    }

    int totalDaysStart = arrStart[0] * daysStartYear + arrStart[1] * daysPerMonth[arrStart[1] - 1] + arrStart[2];
    int totalDaysStop = arrStop[0] * daysStopYear + arrStop[1] * daysPerMonth[arrStop[1] - 1] + arrStop[2];

    int diff = totalDaysStop - totalDaysStart;
}