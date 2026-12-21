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

void TextInput::open(std::string label, std::string text, bool digitsOnly) {
    this->label = std::move(label);
    this->text = std::move(text);
    this->digitsOnly = digitsOnly;
    active = true;
}

TextInput::Result TextInput::handleInput(int key) {
    switch (key) {
        case 27: // Esc
            active = false;
            return Result::Cancelled;
        case '\n': case '\r': case KEY_ENTER:
            active = false;
            return Result::Done;
        case KEY_BACKSPACE: case 127: case '\b':
            if (!text.empty()) text.pop_back();
            return Result::Editing;
    }

    // Plain ASCII only, which also keeps tabs out of the save files.
    bool allowed = digitsOnly ? key >= '0' && key <= '9' : key >= ' ' && key <= '~';
    if (allowed && text.size() < MAX_LENGTH) text += static_cast<char>(key);
    return Result::Editing;
}

std::string TextInput::line() const {
    return label + ": " + text + "_    Enter save  Esc cancel";
}
