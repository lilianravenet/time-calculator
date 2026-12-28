#include "Display.h"
#include "String.h"
#include "Math.h"
#include <cstring>
#include <string>

int main(int argc, char* argv[]) {
    // [year, month, day, hour, minute, second]
    std::string startTime;
    std::string stopTime;

    for (int i = 0; i < argc; i++) {
        if (std::strcmp(argv[i], "-b") == 0 || std::strcmp(argv[i], "--begin") == 0) {
            std::string argvArg = argv[i + 1];
            startTime = argvArg;
        } else if (std::strcmp(argv[i], "-e") == 0 || std::strcmp(argv[i], "--end") == 0) {
            std::string argvArg = argv[i + 1];
            stopTime = argvArg;
        } else if (std::strcmp(argv[i], "-h") == 0 || std::strcmp(argv[i], "--help") == 0) {
            displayHelp();
            return 0;
        }
    }

    int* start = organizeDateTime(parseValue(startTime));
    int* stop  = organizeDateTime(parseValue(stopTime));

    std::string resultDate = calcDate(start, stop);
    std::string resultTime = calcTime(start, stop);

    std::string result;
    if (!isNull(resultDate, resultTime)) {
        result += resultDate;
        result += " ";
        result += resultTime;
    } else {
        result += "NULL";
    }
    
    std::cout << "Time diff: " << result << '\n';

    return 0;
}

