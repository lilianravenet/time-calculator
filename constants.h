#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants {
    constexpr int BUFFER_SIZE = 16;
    constexpr int daysPerMonth = [
        31, // Jan
        28, // Feb
        31, // Mar
        30, // Apr
        31, // May
        30, // Jun
        31, // Jul
        31, // Aug
        30, // Sept
        31, // Oct
        30, // Nov
        31  // Dec
    ];
    // [YEAR, MONTH, DAY, HOUR, MINUTE, SECOND]
}

#endif