#pragma once

#include "tab.hpp"
#include "../session.hpp"

// Nothing but a timer.
class Focus : public Tab {
    private:
        Session& session;

    public:
        explicit Focus(Session& session): session(session) {}

        const char* name() const override { return "Focus"; }

        std::string hints() const override { return "Space start/pause"; }

        void handleInput(int key) override {
            if (key == ' ') session.toggle();
        }

        void update() override {}

        void draw(WINDOW* window) override;
};
