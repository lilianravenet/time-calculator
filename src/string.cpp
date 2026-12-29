#include <algorithm>
#include <bits/stdc++.h>
#include <string>
#include <vector>
#include "String.h"

std::vector<int> organizeDateTime(std::vector<int> array) {
    std::swap(array[0], array[2]);
    return array;
}

std::vector<int> parseValue(const std::string& time) {
    std::vector<int> values(6);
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

    if (position < static_cast<int>(values.size())) values[position] = current;
    return values;
}
