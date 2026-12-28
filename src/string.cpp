#include <algorithm>
#include <bits/stdc++.h>
#include <string>
#include "String.h"

int* organizeDateTime(int* array) {
    std::swap(array[0], array[2]);
    return array;
}

int* parseValue(const std::string time) {
    int* values = new int[3];

    int position = 0;
    int currentValue = 0;

    bool isReadingDigit = false;

    for (auto c : time) {
        if (std::isdigit(c)) {
            currentValue *= 10;
            currentValue += c - '0';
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
