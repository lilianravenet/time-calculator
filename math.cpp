#include <bits/stdc++.h>
#include <string>
#include "Math.h"
#include "Constants.h"

int digitSum(const std::string str) {
    int sum = 0;
    for (char c : str) {
        if (std::isdigit(c)) sum += c - '0';
    }
    return sum;
}

bool isNull(const std::string date, const std::string time) {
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

int getDaysInMonth(const int month, const int year) {
    if (month == 2) return isLeapYear(year) ? 29 : 28;
    return Constants::daysPerMonth[month - 1];
}

int daysSinceYearZero(const int date[]) {
    int year = date[0];
    int month = date[1];
    int day = date[2];

    int totalDays = 0;

    // complete years
    for (int y = 0; y < year; y++) {
        totalDays += 365;
        if (isLeapYear(y)) totalDays++;
    }

    // complete months
    for (int m = 1; m < month; m++) {
        totalDays += getDaysInMonth(m, year);
    }

    // add current day
    totalDays += day;

    return totalDays;
}

std::string calcTime(const int start[], const int stop[]) {
    int totalStart = start[3] * 3600 + start[4] * 60 + start[5];
    int totalStop = stop[3] * 3600 + stop[4] * 60 + stop[5];

    if (midnightCross(start, stop)) totalStop += (24 * 3600);
    int diff = totalStop - totalStart;

    int h = diff / 3600;
    int m = (diff % 3600) / 60;
    int s = diff % 60;
    int results[] = {h, m, s};

    std::string formOutput;
    for (int i = 0; i < 3; i++) {
        if (results[i] < 10) formOutput += "0";
        formOutput += std::to_string(results[i]);
        if (i < 2) formOutput += ":";
    }

    return formOutput;
}

std::string calcDate(const int start[], const int stop[]) {
    int diff = daysSinceYearZero(stop) - daysSinceYearZero(start);

    if (midnightCross(start, stop)) diff--;

    int resultWeek = diff / 7;
    int resultDay = diff % 7;

    std::string weekStr = std::to_string(resultWeek);
    std::string dayStr = std::to_string(resultDay);

    int numOfDigits = dayStr.length();
    if (resultWeek != 0) numOfDigits += weekStr.length();

    std::string formOutput;
    if (resultWeek != 0) {
        formOutput += weekStr;
        formOutput += "w ";
    }
    
    formOutput += dayStr;
    formOutput += "d";

    return formOutput;
}