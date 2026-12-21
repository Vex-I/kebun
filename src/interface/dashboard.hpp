#pragma once

#include "tab.hpp"
#include "widgets.hpp"
#include "../session.hpp"

// Activity list on the left; timer controls and forest overview on the right.
class Dashboard : public Tab {
    private:
        enum class Pane { Activities, Controls };
        enum class Prompt { None, Add, Rename, Remove, FocusLength, BreakLength };

        Session& session;
        Pane pane = Pane::Activities;
        int activityCursor = 0;
        int controlCursor = 0;

        Prompt prompt = Prompt::None;
        TextInput input;

        void moveCursor(int n);
        void activate();
        void handlePrompt(int key);

        void drawActivities(WINDOW* window) const;
        void drawTimer(WINDOW* window) const;
        void drawForest(WINDOW* window) const;

    public:
        explicit Dashboard(Session& session): session(session) {}

        const char* name() const override { return "Dashboard"; }

        std::string hints() const override;

        bool capturesInput() const override { return prompt != Prompt::None; }

        void handleInput(int key) override;

        void update() override {}

        void draw(WINDOW* window) override;
};
