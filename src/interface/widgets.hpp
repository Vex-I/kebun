#pragma once

#include <curses.h>
#include <string>

// Below this, panels won't fit.
const int MIN_WIDTH = 40;
const int MIN_HEIGHT = 15;

// Prints a notice and returns false if the window is too small for panels.
bool checkSize(WINDOW* window);

void drawFrame(WINDOW* window, const char* title, bool focused);

// A row of text inside a frame.
void drawItem(WINDOW* window, int y, const std::string& text, bool selected);
