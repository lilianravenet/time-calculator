#ifndef TIME_MATH_H
#define TIME_MATH_H

#include <bits/stdc++.h>
#include <string>

int digitSum(const std::string& str);
bool isNull(const std::string& str);
bool isLeapYear(const int year);
bool midnightCross(const int start[], const int stop[]);
int getDaysInMonth(int month, int year);
int daysSinceYearZero(const int date[]);
std::string calcTime(const int start[], const int stop[]);
std::string calcDate(const int start[], const int stop[]);

#endif