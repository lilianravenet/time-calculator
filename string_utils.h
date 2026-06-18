#ifndef STRING_UTILS_H
#define STRING_UTILS_H

#include <cstring>

char* intToStr(int value);
int strToInt(const char* str);
bool strCompare(const char* str1, const char* str2);
void appendStr(char* str, const char* modif);
int* parseValue(const char* time);

#endif