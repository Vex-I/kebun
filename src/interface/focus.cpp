#include "focus.hpp"

#include <algorithm>
#include "../theme.hpp"

static void printCentered(WINDOW* window, int y, const std::string& text) {
    int x = std::max(0, (getmaxx(window) - static_cast<int>(text.size())) / 2);
    mvwaddnstr(window, y, x, text.c_str(), getmaxx(window));
}

void Focus::draw(WINDOW* window) {
    const Timer& timer = session.timer;
    int y = std::max(0, getmaxy(window) / 2 - 2);

    bool isBreak = session.phase == Session::Phase::Break;
    printCentered(window, y, isBreak ? "Break" : session.activity());

    wattron(window, COLOR_PAIR(PAIR_ACCENT) | A_BOLD);
    printCentered(window, y + 2, formatTime(timer.remaining()));
    wattroff(window, COLOR_PAIR(PAIR_ACCENT) | A_BOLD);

    printCentered(window, y + 4, (isBreak ? "Break " : "Session ") + formatTime(timer.elapsed()) +
                                 " / " + formatTime(timer.getLength()));

    if (timer.getState() == Timer::State::Paused)
        printCentered(window, y + 5, "Paused");
}
