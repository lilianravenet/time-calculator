#ifndef TIME_MATH_H
#define TIME_MATH_H

int digitSum(const char* str);
bool isNull(const char* date, const char* time);
bool isLeapYear(const int year);
bool midnightCross(const int start[], const int stop[]);
int getDaysInMonth(int month, int year);
int daysSinceYearZero(const int date[]);
char* calcTime(const int arrStart[], const int arrStop[]);
char* calcDate(const int arrStart[], const int arrStop[]);

#endif