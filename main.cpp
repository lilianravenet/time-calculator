#include <unistd.h>
#include <iostream>
#include <cstring>
#include <cstdlib>
#include <vector>

int buffSize = 16;

char* intToStr(int value) { // this one
    char* str = new char[buffSize];
    int i = 0;

    do {
        str[i++] = (value % 10) + '0';
        value /= 10;
    } while (value > 0);

    int final = i;
    str[i] = '\0';

    char* strReverse = new char[buffSize];

    for (int j = 0; j < final; j++) {
        strReverse[j] = str[final - 1 - j];
    }

    strReverse[final] = '\0';
    
    return strReverse;
}

void appendStr(char* str, const char* modif) { // this one too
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
    int len = 0;

    while (str[len] != '\0') len++;

    write(1, str, len);
}

void println(const char* str) {
    print(str);
    print("\n");
}

int* parseValue(const char* time) { // also this one
    int* values = new int[buffSize];

    int i = 0;
    while (*(time + i) != '\0') i++;

    char* timeStr = new char[i + 1];
    strcpy(timeStr, time);

    char* token = strtok(timeStr, ":");

    while (token != NULL) {
        for (int i = 0; i < buffSize; i++) {
            values[i] = atoi(token); // remove atoi
        }
        token = strtok(NULL, ":");
    }
    
    delete[] timeStr;
    return values;
}

char* doMath(const int arrStart[], const int arrStop[]) { // aaand this one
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
            *zero = '0';
            // *zero[0] = '0';
            appendStr(formOutput, zero);
            delete[] zero;
        }

        appendStr(formOutput, intToStr(results[i]));
        
        if (i <= 1) {
            char* colon = new char[1];
            *colon = ':';
            // *colon[0] = ':';
            appendStr(formOutput, colon);
            delete[] colon;
        }
    }

    return formOutput;
}

void displayHelp() {
    println("C++ TIME CALCULATOR");
    println("flags:");
    println("-b or --begin    start time");
    println("-e or --end      stop time");
    println("-h or --help     display this help");
    println("");
    println("24h format:      HH:MM:SS");
    println("Example usage:   ./main -b 11:06:04 -e 17:14:03");
}

int main(int argc, char* argv[]) {
    char* startTime = new char[buffSize];
    char* stopTime = new char[buffSize];

    for (int i = 0; i < argc; i++) {
        int j;

        if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--begin") == 0) { 
            char* argvArg = argv[i + 1];
            for (j = 0; argvArg[j] != '\0'; j++) {
                startTime[i] = argvArg[j];
            }
            startTime[i] = '\0';
        } else if (strcmp(argv[i], "-e") == 0 || strcmp(argv[i], "--end") == 0) {
            char* argvArg = argv[i + 1];
            for (j = 0; argvArg[j] != '\0'; j++) {
                stopTime[i] = argvArg[j];
            }
            stopTime[i] = '\0';
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            displayHelp();
        }
    }

    int* startArr = parseValue(startTime);
    int* stopArr = parseValue(stopTime);
    char* result = doMath(startArr, stopArr); // can't use .data()
    
    print("Time diff: ");
    println(result);
    
    delete[] startTime;
    delete[] stopTime;

    return 0;
}
