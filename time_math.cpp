#include "time_math.h"
#include "string_utils.h"
#include "constants.h"

<<<<<<< HEAD
char* doMath(const int arrStart[], const int arrStop[]) {
    int totalSecsStart = arrStart[0] * 3600 + arrStart[1] * 60 + arrStart[2];
    int totalSecsStop = arrStop[0] * 3600 + arrStop[1] * 60 + arrStop[2];
=======
bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int getDaysInMonth(int month, int year) {
    if (month == 2) {
        return isLeapYear(year) ? 29 : 28;
    }
    return Constants::daysPerMonth[month - 1];
}

int daysSinceYearZero(const int date[]) {
    int year = date[0];
    int month = date[1];
    int day = date[2];

    int totalDays = 0;

    // complete years
    for (int y = 0; y < year; y++) {
        if (isLeapYear(y)) {
            totalDays += 366;
        } else {
            totalDays += 365;
        }
    }

    // complete months
    for (int m = 1; m < month; m++) {
        totalDays += getDaysInMonth(m, year);
    }

    // add current day
    totalDays += day;

    return totalDays;
}

char* calcTime(const int arrStart[], const int arrStop[]) {
    int totalSecsStart = arrStart[3] * 3600 + arrStart[4] * 60 + arrStart[5];
    int totalSecsStop = arrStop[3] * 3600 + arrStop[4] * 60 + arrStop[5];
>>>>>>> no-librairies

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
<<<<<<< HEAD
=======
}

char* calcDate(const int arrStart[], const int arrStop[]) {
    int diff = daysSinceYearZero(arrStop) - daysSinceYearZero(arrStart);
    char* diffStr = intToStr(diff);
    int numOfDigits = strLen(diffStr);
    char* formOutput = new char[numOfDigits + 2];
    formOutput[0] = '\0';

    appendStr(formOutput, diffStr);
    appendStr(formOutput, "d");

    delete[] diffStr;

    return formOutput;
>>>>>>> no-librairies
}