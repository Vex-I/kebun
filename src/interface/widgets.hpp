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

// A line of text typed by the user, shown in the status bar.
class TextInput {
    public:
        enum class Result { Editing, Done, Cancelled };

        void open(std::string label, std::string text = "", bool digitsOnly = false);
        bool isOpen() const { return active; }
        const std::string& value() const { return text; }

        // Closes on Enter or Esc.
        Result handleInput(int key);

        // What goes into the status bar.
        std::string line() const;

    private:
        static const std::size_t MAX_LENGTH = 32;

        std::string label;
        std::string text;
        bool digitsOnly = false;
        bool active = false;
};
