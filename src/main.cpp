#include "Help.h"
#include "Math.h"
#include "String.h"
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Use -h or --help for more information\n";
        return 0;
    }

    // [year, month, day, hour, minute, second]
    std::string startTime = "01/01/1970 00:00:00";
    std::string stopTime  = "01/01/1970 00:00:00";

    for (int i = 1; i < argc; i++) {
        if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help")  == 0) displayHelp();
        if (argc != i + 1) {
            if      (std::strcmp(argv[i], "-b") == 0 || std::strcmp(argv[i], "--begin") == 0) startTime = argv[i++];
            else if (std::strcmp(argv[i], "-e") == 0 || std::strcmp(argv[i], "--end")   == 0) stopTime  = argv[i++];
        }
    }

    const std::vector<int> start = organizeDateTime(parseValue(startTime));
    const std::vector<int> stop  = organizeDateTime(parseValue(stopTime));
    const std::string date = calcDate(start, stop);
    const std::string time = calcTime(start, stop);

    std::string final = "Null";
    if (!isNull(date) || !isNull(time)) final = date + ' ' + time;
    std::cout << "Time diff: " << final << '\n';

    return 0;
}
