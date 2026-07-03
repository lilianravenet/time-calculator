#include "ncurses.h"
#include "terminal.h"

void setup() {
    openTerminal();
    initscr();
}

void stop() {
    endwin();
}

void loop() {
    refresh();
    // wrefresh(win);
}