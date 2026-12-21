#pragma once

#include "tab.hpp"
#include "../session.hpp"

// Nothing but a timer.
class Focus : public Tab {
    private:
        const Session& session;

    public:
        explicit Focus(const Session& session): session(session) {}

        const char* name() const override { return "Focus"; }

        void handleInput(int) override {}

        void update() override {}

        void draw(WINDOW* window) override;
};
