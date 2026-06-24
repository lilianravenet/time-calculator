#ifndef STRING_UTILS_H
#define STRING_UTILS_H

char* intToStr(int value);
int strToInt(const char* str);
int strCompare(const char* str1, const char* str2);
int strLen(const char* str);
char* strCopy(const char* str);
bool isDigit(const char c);
void appendStr(char* str, const char* modif);
void organizeDateTime(int* array);
int* parseValue(const char* time);

#endif