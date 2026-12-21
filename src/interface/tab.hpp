#pragma once

#include <ncurses.h>
#include <string>

class Tab {
    public: 
        virtual ~Tab() = default;

        // Shown in the tab bar.
        virtual const char* name() const = 0;

        // Keys worth knowing about, shown at the bottom of the screen.
        virtual std::string hints() const { return ""; }

        // While true, every key goes to the tab, even q and Tab. For typing.
        virtual bool capturesInput() const { return false; }

        virtual void handleInput(int key) = 0;

        virtual void update() = 0;

        virtual void draw(WINDOW* window) = 0;
};
