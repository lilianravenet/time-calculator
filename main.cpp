#include <iostream>
#include <string>
#include <cstring>
#include <vector>

void appendStr(char* str, const char* modif) {
    size_t modifLen = strlen(modif);

    for (int i = 0; i < 16; i++) {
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

std::vector<int> parseValue(const std::string& time) {
    std::vector<int> values;

    char* timeStr = new char[time.length() + 1];
    strcpy(timeStr, time.c_str());

    char* token = strtok(timeStr, ":");

    while (token != NULL) {
        values.push_back(atoi(token));
        token = strtok(NULL, ":");
    }
    
    delete[] timeStr;
    return values;
}

char* doMath(const int arrStart[], const int arrStop[]) {
    int totalSecsStart = arrStart[0] * 3600 + arrStart[1] * 60 + arrStart[2];
    int totalSecsStop = arrStop[0] * 3600 + arrStop[1] * 60 + arrStop[2];

    int diff = totalSecsStop - totalSecsStart;

    int resultHour = diff / 3600;
    int resultMinute = (diff % 3600) / 60;
    int resultSec = diff % 60;

    int results[] = {
        resultHour,
        resultMinute,
        resultSec
    };

    char* formOutput = new char[16];

    for (int i = 0; i < 3; i++) {
        if (results[i] < 10) {
            for (int i = 0; i < 16; i++) {
                if (formOutput[i] == '\0') {
                    formOutput[i] = '0';
                    formOutput[i+1] = '\0';

                    break;
                }
            }
            // formOutput += "0";
        }
        formOutput += std::to_string(results[i]);
        if (i <= 1) formOutput += ":";
    }

    return formOutput;
}

void displayHelp() {
    std::cout << "C++ TIME CALCULATOR\n";
    std::cout << "flags:\n";
    std::cout << "-b or --begin    start time\n";
    std::cout << "-e or --end      stop time\n";
    std::cout << "-h or --help     display this help\n";
    std::cout << "\n24h format:      hour:minute:second\n";
    std::cout << "Example usage:   ./main -b 11:06:04 -e 16:14:03\n";
}

int main(int argc, char* argv[]) {
    char* startTime = new char[16];
    char* stopTime = new char[16];

    for (int i = 0; i < argc; i++) {
        if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--begin") == 0) {
            int i;
            for (i = 0; argvArg[i] != '/0'; i++) {
                startTime[i] = argvArg[i];
            }
            startTime[i] = '/0';
        } else if (strcmp(argv[i], "-e") == 0 || strcmp(argv[i], "--end") == 0) {
            int i;
            for (i = 0; argvArg[i] != '/0'; i++) {
                stopTime[i] = argvArg[i];
            }
            stopTime[i] = '/0';
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            displayHelp();
        }
    }

    std::vector<int> startArr = parseValue(startTime);
    std::vector<int> stopArr = parseValue(stopTime);
    std::string result = doMath(startArr.data(), stopArr.data());
    
    std::cout << "Time diff: " << result << "\n";
    
    delete[] startTime;
    delete[] stopTime;

    return 0;
}
