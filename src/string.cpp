#include <algorithm>
#include <bits/stdc++.h>
#include <string>
#include "String.h"

int* organizeDateTime(int array[]) {
    std::swap(array[0], array[2]);
    return array;
}

int* parseValue(const std::string& time) {
    int* values = new int[3];
    int position = 0;
    int current = 0;

    bool isReadingDigit = false;
    for (char c : time) {
        if (std::isdigit(c)) {
            current *= 10;
            current += c - '0';
            isReadingDigit = true;
        } else if (isReadingDigit) {
            values[position++] = current;
            current = 0;
            isReadingDigit = false;
        }
    }

    values[position] = current;
    return values;
}
