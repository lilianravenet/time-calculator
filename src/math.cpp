#include <bits/stdc++.h>
#include <string>
#include <vector>
#include "Math.h"
#include "Constants.h"

bool isNull(const std::string& str) {
    for (char c : str) {
        if (std::isdigit(c) && c != '0') return false;
    }
    return true;
}

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

bool midnightCross(const std::vector<int>& start, const std::vector<int>& stop) {
    // totalStartSeconds > totalStopSeconds
    return start[Constants::HOUR] * 3600 + start[Constants::MINUTE] * 60 + start[Constants::SECOND] > stop[Constants::HOUR] * 3600 + stop[Constants::MINUTE] * 60 + stop[Constants::SECOND];
}

int getDaysInMonth(const int month, const int year) {
    if (month == 2) return isLeapYear(year) ? 29 : 28;
    return Constants::daysPerMonth[month - 1];
}

int daysSinceYearZero(const std::vector<int>& date) {
    // date[%Y, %m, %d]
    int totalDays = 0;
    // complete years
    for (int y = 0; y < date[Constants::YEAR]; y++) {
        totalDays += 365;
        if (isLeapYear(y)) totalDays++;
    }
    // complete months
    for (int m = 1; m < date[Constants::MONTH]; m++) {
        totalDays += getDaysInMonth(m, date[Constants::YEAR]);
    }
    // add current day
    totalDays += date[Constants::DAY];

    return totalDays;
}

std::string calcTime(const std::vector<int>& start, const std::vector<int>& stop) {
    const int totalStart = start[Constants::HOUR] * 3600 + start[Constants::MINUTE] * 60 + start[Constants::SECOND];
    const int totalStop  = stop[Constants::HOUR]  * 3600 + stop[Constants::MINUTE]  * 60 + stop[Constants::SECOND];
    // add one day to diff if there's a midnight crossing
    int diff = totalStop - totalStart;
    if (midnightCross(start, stop)) diff += 24 * 3600;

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

std::string calcDate(const std::vector<int>& start, const std::vector<int>& stop) {
    int diff = daysSinceYearZero(stop) - daysSinceYearZero(start);
    if (midnightCross(start, stop)) diff--;

    const int weeks = diff / 7;
    const int days  = diff % 7;

    const std::string weekStr = std::to_string(weeks);
    const std::string dayStr  = std::to_string(days);

    std::string formOutput = dayStr + 'd';
    if (weeks != 0) formOutput.insert(0, weekStr + "w ");

    return formOutput;
}