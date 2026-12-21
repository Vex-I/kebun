#pragma once

#include "tab.hpp"
#include "../session.hpp"

// List of trees on the left, and the map they stand on at the right.
class Forest : public Tab {
    private:
        const Session& session;
        int cursor = 0;

        // Center of the view. Follows the selected tree until moved by hand.
        Cell camera{0, 0};
        bool following = true;

        // Grown trees, followed by the sapling if there is one.
        int count() const;
        const Tree& at(int index) const;
        bool isGrowing(int index) const;

        void moveCursor(int n);
        void moveCamera(int x, int y);

        void drawList(WINDOW* window) const;
        void drawMap(WINDOW* window) const;

    public:
        explicit Forest(const Session& session): session(session) {}

        const char* name() const override { return "Forest"; }

        std::string hints() const override {
            return "wasd move  j/k select  Enter go to tree";
        }

        void handleInput(int key) override;

        void update() override;

        void draw(WINDOW* window) override;
};
