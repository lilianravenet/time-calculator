#ifndef TIME_MATH_H
#define TIME_MATH_H

#include <bits/stdc++.h>
#include <string>
#include <vector>

int digitSum(const std::string& str);
bool isNull(const std::string& str);
bool isLeapYear(const int year);
bool midnightCross(const std::vector<int>& start, const std::vector<int>& stop);
int getDaysInMonth(int month, int year);
int daysSinceYearZero(const std::vector<int>& date);
std::string calcTime(const std::vector<int>& start, const std::vector<int>& stop);
std::string calcDate(const std::vector<int>& start, const std::vector<int>& stop);

#endif