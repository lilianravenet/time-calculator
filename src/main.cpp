#include "Help.h"
#include "Math.h"
#include "String.h"
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    // [year, month, day, hour, minute, second]
    std::string startTime;
    std::string stopTime;

    if (argc < 2) {
        std::cout << "Use -h or --help for more information\n";
        return 0;
    }

    for (int i = 0; i < argc; i++) {
        if (std::strcmp(argv[i], "-b") == 0 || std::strcmp(argv[i], "--begin") == 0) {
            std::string arg = argv[i + 1];
            startTime = arg;
        } else if (std::strcmp(argv[i], "-e") == 0 || std::strcmp(argv[i], "--end") == 0) {
            std::string arg = argv[i + 1];
            stopTime = arg;
        } else if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            displayHelp();
            return 0;
        }
    }

    std::vector<int> start = organizeDateTime(parseValue(startTime));
    std::vector<int> stop  = organizeDateTime(parseValue(stopTime));
    std::string date = calcDate(start, stop);
    std::string time = calcTime(start, stop);

    std::string result = "Null";
    if (!isNull(date) && !isNull(time)) result = date + ' ' + time;
    std::cout << "Time diff: " << result << '\n';

    return 0;
}
