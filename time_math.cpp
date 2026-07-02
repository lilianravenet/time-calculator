#include "time_math.h"
#include "string_utils.h"
#include "constants.h"

int digitSum(const char* str) {
    int sum = 0;

    for (int i = 0; str[i]; ++i) {
        if (isDigit(str[i])) {
            char* digit = new char[2];
            digit[0] = str[i];
            digit[1] = '\0';
            sum += strToInt(digit);
        }
    }

    return sum;
}

bool isNull(const char* date, const char* time) {
    return digitSum(date) + digitSum(time) == 0;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool midnightCross(const int start[], const int stop[]) {
    int startSecs = start[3] * 3600 + start[4] * 60 + start[5];
    int stopSecs = stop[3] * 3600 + stop[4] * 60 + stop[5];

    return startSecs > stopSecs;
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

    if (midnightCross(arrStart, arrStop)) {
        totalSecsStop += (24 * 3600);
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

char* calcDate(const int arrStart[], const int arrStop[]) {
    int diff = daysSinceYearZero(arrStop) - daysSinceYearZero(arrStart);

    if (midnightCross(arrStart, arrStop)) {
        diff--;
    }

    int resultWeek = diff / 7;
    int resultDay = diff % 7;

    char* weekStr = intToStr(resultWeek);
    char* dayStr = intToStr(resultDay);

    int numOfDigits;

    if (resultWeek != 0) {
        numOfDigits = strLen(weekStr) + strLen(dayStr);
    } else {
        numOfDigits = strLen(dayStr);
    }

    char* formOutput = new char[numOfDigits + 4];
    formOutput[0] = '\0';

    if (resultWeek != 0) {
        appendStr(formOutput, weekStr);
        appendStr(formOutput, "w ");
    }
    
    appendStr(formOutput, dayStr);
    appendStr(formOutput, "d");

    delete[] weekStr;
    delete[] dayStr;

    return formOutput;
}