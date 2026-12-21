#pragma once

#include <ncurses.h>

class Tab {
    public: 
        virtual ~Tab() = default;

        // Shown in the tab bar.
        virtual const char* name() const = 0;

        virtual void handleInput(int key) = 0;

        virtual void update() = 0;

        virtual void draw(WINDOW* window) = 0;
};
