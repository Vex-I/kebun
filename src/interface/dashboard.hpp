#pragma once

#include "tab.hpp"
#include "../session.hpp"

// Activity list on the left; timer controls and forest overview on the right.
class Dashboard : public Tab {
    private:
        enum class Pane { Activities, Controls };

        Session& session;
        Pane pane = Pane::Activities;
        int activityCursor = 0;
        int controlCursor = 0;

        void moveCursor(int n);
        void activate();

        void drawActivities(WINDOW* window) const;
        void drawTimer(WINDOW* window) const;
        void drawForest(WINDOW* window) const;

    public:
        explicit Dashboard(Session& session): session(session) {}

        const char* name() const override { return "Dashboard"; }

        std::string hints() const override;

        void handleInput(int key) override;

        void update() override {}

        void draw(WINDOW* window) override;
};
