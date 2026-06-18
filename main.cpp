#include <iostream>
#include <cstring>
#include <cstdlib>
#include <vector>

int buffSize = 16;

char* intToStr(int value) {
    char* str = new char[buffSize];
    int i;

    do {
        str[i++] = (value % 10) + '0';
        value /= 10;
    } while (value > 0);

    int final = i;
    str[i] = '\0';

    char* strReverse = new char[buffSize];
    int j;

    for (; i >= 0; i--) {
        for (j = 0; j < final; j++) {
            strReverse[j] = str[i];
        }
    }
    return strReverse;
}

void appendStr(char* str, const char* modif) {
    size_t modifLen = strlen(modif);

    for (int i = 0; i < buffSize; i++) {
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

void print(const char* str) {
    int i = 0;

    while (str[i] != '\0') len++;

    write(1, str, i);
}

void println(const char* str) {
    print(str);
    print("\n");
}

int* parseValue(const char* time) {
    int* values = new int[buffSize];
    // int valuesLen = 0;

    char* timeStr = new char[time.length() + 1];
    strcpy(timeStr, time.c_str());

    char* token = strtok(timeStr, ":");

    while (token != NULL) {
        for (int i = 0; i < buffSize; i++) {
            values[i] = atoi(token); // remove atoi
            // valuesLen++;
        }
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

    char* formOutput = new char[buffSize];

    for (int i = 0; i < 3; i++) {
        if (results[i] < 10) {
            char* zero = new char[1];
            *zero[0] = '0';
            appendStr(formOutput, zero);
            delete[] zero;
        }

        appendStr(formOutput, intToStr(results[i]));
        
        if (i <= 1) {
            char* colon = new char[1];
            *colon[0] = ':';
            appendStr(formOutput, colon);
            delete[] colon;
        }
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
    std::cout << "Example usage:   ./main -b 11:06:04 -e 17:14:03\n";
}

int main(int argc, char* argv[]) {
    char* startTime = new char[buffSize];
    char* stopTime = new char[buffSize];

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

    int* startArr = parseValue(startTime);
    int* stopArr = parseValue(stopTime);
    char* result = doMath(startArr.data(), stopArr.data()); // check if working tomorrow
    
    print("Time diff: ");
    println(result);
    // std::cout << "Time diff: " << result << "\n";
    
    delete[] startTime;
    delete[] stopTime;

    return 0;
}
