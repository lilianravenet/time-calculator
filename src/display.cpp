#include "Display.h"
#include <iostream>

void displayHelp() {
    std::cout << "C++ TIME CALCULATOR\n";
    std::cout << "flags: \n";
    std::cout << "-b or --begin  start time\n";
    std::cout << "-e or --end    stop time\n";
    std::cout << "-h or --help   display this help\n\n";
    std::cout << "24h format:    DD/MM/YYYY HH:MM:SS\n";
    std::cout << "Example:       ./main -b \"01/01/1970 11:06:04\" -e \"27/12/2026 10:18:12\"\n";
}
