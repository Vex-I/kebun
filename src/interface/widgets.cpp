#include "widgets.hpp"

#include "../theme.hpp"

bool checkSize(WINDOW* window) {
    if (getmaxy(window) >= MIN_HEIGHT && getmaxx(window) >= MIN_WIDTH)
        return true;

    mvwaddnstr(window, 0, 0, "Terminal too small", getmaxx(window));
    return false;
}

void drawFrame(WINDOW* window, const char* title, bool focused) {
    int attributes = focused ? COLOR_PAIR(PAIR_ACCENT) | A_BOLD : 0;
    wattron(window, attributes);
    box(window, 0, 0);
    mvwprintw(window, 0, 2, " %s ", title);
    wattroff(window, attributes);
}

void drawItem(WINDOW* window, int y, const std::string& text, bool selected) {
    if (selected) wattron(window, A_REVERSE);
    mvwaddnstr(window, y, 2, text.c_str(), getmaxx(window) - 4);
    if (selected) wattroff(window, A_REVERSE);
}
