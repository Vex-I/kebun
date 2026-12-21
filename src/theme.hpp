#pragma once

#include <curses.h>

enum ColorPair {
    PAIR_NORMAL = 1,  
    PAIR_ACCENT = 2,  
    PAIR_TRUNK = 3,
    PAIR_LEAF = 4,
};

void initColors();
