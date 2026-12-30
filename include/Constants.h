#ifndef CONSTANTS_H
#define CONSTANTS_H

namespace Constants {
    inline constexpr int daysPerMonth[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    // [YEAR, MONTH, DAY, HOUR, MINUTE, SECOND]
    const enum Element : std::size_t {
        YEAR = 0,
        MONTH,
        DAY,
        HOUR,
        MINUTE,
        SECOND,
        ElementCount
    };
}

#endif
