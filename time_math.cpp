#include "time_math.h"
#include "string_utils.h"
#include "constants.h"

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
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
    int daysStartYear = 365;
    int daysStopYear = 365;

    if (isLeapYear(arrStart[0])) {
        daysStartYear = 366;
        Constants::daysPerMonth[1] = 29;
    }

    int totalDaysStart = arrStart[0] * daysStartYear + arrStart[1] * Constants::daysPerMonth[arrStart[1] - 1] + arrStart[2];

    if (isLeapYear(arrStop[0])) {
        daysStopYear = 366;
        Constants::daysPerMonth[1] = 29;
    } else {
        Constants::daysPerMonth[1] = 28;
    }

    int totalDaysStop = arrStop[0] * daysStopYear + arrStop[1] * Constants::daysPerMonth[arrStop[1] - 1] + arrStop[2];
    if (Constants::daysPerMonth[1] == 29) Constants::daysPerMonth[1] = 28;

    int diff = 0;
    int currentYear = arrStart[0];
    int currentMonth = arrStart[1];
    int currentDay = arrStart[2];
    for ( ; currentYear <= arrStop[0]; currentYear++) {                                      // year counter
        for ( ; currentMonth <= 12; currentMonth++) {                                        // month counter
            for ( ; currentDay <= Constants::daysPerMonth[currentMonth - 1]; currentDay++) { // day counter
                diff++;
            }
            currentDay = 1;
        }
        currentMonth = 1;
    }

    int resultYear;

    char* formOutput = new char[11];
    formOutput[0] = '\0';
}