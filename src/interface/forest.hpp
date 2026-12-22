#pragma once

#include "tab.hpp"
#include "widgets.hpp"
#include "../session.hpp"

// List of trees on the left, and the map they stand on at the right. Or, when
// looking at one tree in detail, its info on the left and the tree at the right.
class Forest : public Tab {
    private:
        Session& session;
        int cursor = 0;
        TextInput input; // for naming the selected tree
        bool detailed = false; // looking at the selected tree up close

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
        void drawInfo(WINDOW* window) const;
        void drawCloseUp(WINDOW* window) const;

    public:
        explicit Forest(Session& session): session(session) {}

        const char* name() const override { return "Forest"; }

        std::string hints() const override {
            if (input.isOpen()) return input.line();
            if (detailed) return "j/k previous/next  r name  Esc back";
            return "wasd move  j/k select  Enter look closer  c center  r name";
        }

        bool capturesInput() const override { return input.isOpen(); }

        void handleInput(int key) override;

        void update() override;

        void draw(WINDOW* window) override;
};
