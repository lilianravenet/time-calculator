#include "string_utils.h"
#include "constants.h"

char* intToStr(int value) {
    char* str = new char[Constants::BUFFER_SIZE];
    int i = 0;

    do {
        str[i++] = (value % 10) + '0';
        value /= 10;
    } while (value > 0);

    int final = i;
    str[i] = '\0';

    char* strReverse = new char[Constants::BUFFER_SIZE];

    for (int j = 0; j < final; j++) {
        strReverse[j] = str[final - 1 - j];
    }

    strReverse[final] = '\0';
    delete[] str;

    return strReverse;
}

int strToInt(const char* str) {
    int result = 0;

    for (int i = 0; str[i] != '\0'; i++) {
        result *= 10;
        result += str[i] - '0';
    }

    return result;
}

int strCompare(const char* str1, const char* str2) {
    int i = 0;
    
    while (str1[i] == str2[i]) {
        if (str1[i] == '\0') {
            return 0;
        }

        i++;
    }

    return str1[i] - str2[i];
}

int strLen(const char* str) {
    int i = 0;

    while (str[i] != '\0') {
        i++;
    }

    return i;
}

char* strCopy(const char* str) {
    int size = strLen(str);
    char* copy = new char[size++];

    int i = 0;
    while (i < size) {
        copy[i] = str[i];
        i++;
    }
    copy[i] = '\0';

    return copy;
}

bool isDigit(const char c) {
    return c >= '0' && c <= '9';
}

void appendStr(char* str, const char* modif) {
    int modifLen = strLen(modif);

    for (int i = 0; i < Constants::BUFFER_SIZE; i++) {
        if (*(str + i) == '\0') {
            int j;
            for (j = 0; j < modifLen; j++) {
                *(str + i + j) = *(modif + j);
            }
            *(str + i + j) = '\0';

            break;
        }
    }
}

int* organizeDateTime(int* array) {
    // "DD/MM/YYYY HH:MM:SS" -> [YYYY, MM, DD, HH, MM, SS]

    int bucket = array[0];
    array[0] = array[2];
    array[2] = bucket;

    return array;
}

int* parseValue(const char* time) {
    int* values = new int[6];

    int position = 0;
    int currentValue = 0;

    bool isReadingDigit = false;

    for (int i = 0; time[i] != '\0'; i++) {
        if (isDigit(time[i])) {
            currentValue *= 10;
            currentValue += time[i] - '0';

            isReadingDigit = true;
        } else if (isReadingDigit) {
            values[position++] = currentValue;
            currentValue = 0;
            
            isReadingDigit = false;
        }
    }

    values[position] = currentValue;

    return values;
}