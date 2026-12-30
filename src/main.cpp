#include "Help.h"
#include "Math.h"
#include "String.h"
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Use -h or --help for more information\n";
        return 1;
    }

    // [year, month, day, hour, minute, second]
    std::string startTime = "01/01/1970 00:00:00";
    std::string stopTime  = "01/01/1970 00:00:00";

    for (int i = 1; i < argc; i++) {
        if (std::string_view(argv[i]) == "-h" || std::string_view(argv[i]) == "--help") {
            displayHelp();
            return 0;
        }
        if (argc > i + 1) {
            if      (std::string_view(argv[i]) == "-b" || std::string_view(argv[i]) == "--begin") startTime = argv[++i];
            else if (std::string_view(argv[i]) == "-e" || std::string_view(argv[i]) == "--end")   stopTime  = argv[++i];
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
