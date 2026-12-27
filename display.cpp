#include "display.h"
#include <unistd.h>

void print(const char* str) {
    int len = 0;
    while (str[len] != '\0') len++;

    write(1, str, len);
}

void println(const char* str) {
    print(str);
    print("\n");
}

void displayHelp() {
    println("C++ TIME CALCULATOR");
    println("flags:");
    println("-b or --begin    start time");
    println("-e or --end      stop time");
    println("-h or --help     display this help");
    println("");
    println("24h format:      DD/MM/YYYY HH:MM:SS");
    println("Example usage:   ./main -b \"9/3/2012 11:06:04\" -e \"26/6/2026 17:14:03\"");
}