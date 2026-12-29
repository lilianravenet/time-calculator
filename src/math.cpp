#include <bits/stdc++.h>
#include <string>
#include "Math.h"
#include "Constants.h"

int digitSum(const std::string& str) {
    int sum = 0;
    for (char c : str) {
        if (std::isdigit(c)) sum += c - '0';
    }
    return sum;
}

bool isNull(const std::string& str) {
    return digitSum(str) == 0;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool midnightCross(const int start[], const int stop[]) {
    // totalStartSeconds > totalStopSeconds
    return start[3] * 3600 + start[4] * 60 + start[5] > stop[3] * 3600 + stop[4] * 60 + stop[5];
}

int getDaysInMonth(const int month, const int year) {
    if (month == 2) return isLeapYear(year) ? 29 : 28;
    return Constants::daysPerMonth[month - 1];
}

int daysSinceYearZero(const int date[]) {
    // date[%Y, %m, %d]
    int totalDays = 0;
    // complete years
    for (int y = 0; y < date[0]; y++) {
        totalDays += 365;
        if (isLeapYear(y)) totalDays++;
    }
    // complete months
    for (int m = 1; m < date[1]; m++) {
        totalDays += getDaysInMonth(m, date[0]);
    }
    // add current day
    totalDays += date[2];

    return totalDays;
}

std::string calcTime(const int start[], const int stop[]) {
    const int totalStart = start[3] * 3600 + start[4] * 60 + start[5];
    int totalStop = stop[3] * 3600 + stop[4] * 60 + stop[5];

    if (midnightCross(start, stop)) totalStop += (24 * 3600);
    const int diff = totalStop - totalStart;

    // %H, %M, %S
    const int results[] = {
        diff / 3600,
        diff % 3600 / 60,
        diff % 60
    };

    std::string formOutput;
    for (int i = 0; i < 3; i++) {
        if (results[i] < 10) formOutput += '0';
        formOutput += std::to_string(results[i]);
        if (i < 2) formOutput += ':';
    }

    return formOutput;
}

std::string calcDate(const int start[], const int stop[]) {
    int diff = daysSinceYearZero(stop) - daysSinceYearZero(start);
    if (midnightCross(start, stop)) diff--;

    const int resultWeek = diff / 7;
    const int resultDay  = diff % 7;

    const std::string weekStr = std::to_string(resultWeek);
    const std::string dayStr  = std::to_string(resultDay);

    std::string formOutput;
    if (resultWeek != 0) formOutput += weekStr + "w ";
    formOutput += dayStr + 'd';

    return formOutput;
}