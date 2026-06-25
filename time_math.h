#ifndef TIME_MATH_H
#define TIME_MATH_H

bool isLeapYear(const int year);
int getDaysInMonth(int month, int year);
int daysSinceYearZero(const int date[]);
char* calcTime(const int arrStart[], const int arrStop[]);
char* calcDate(const int arrStart[], const int arrStop[]);

#endif