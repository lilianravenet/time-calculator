#ifndef MATH_H
#define MATH_H

#include <bits/stdc++.h>
#include <string>
#include <vector>
#include "Constants.h"

bool isNull(const std::string& str);
bool isLeapYear(const int year);
bool midnightCross(const std::vector<int>& start, const std::vector<int>& stop);
int getDaysInMonth(const int month, const int year);
int daysSinceYearZero(const std::vector<int>& date);
std::string calcTime(const std::vector<int>& start, const std::vector<int>& stop);
std::string calcDate(const std::vector<int>& start, const std::vector<int>& stop);

#endif