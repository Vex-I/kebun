#pragma once

#include <algorithm>
#include <curses.h>
#include <memory>
#include <vector>
#include "notify.hpp"
#include "session.hpp"
#include "theme.hpp"
#include "interface/dashboard.hpp"
#include "interface/focus.hpp"
#include "interface/forest.hpp"

// initializes the app, capture inputs, and communicates between the user and
// the app.
//
// Each tab is a window in itself.

class Client {
    private:
        Session session;
        std::vector<std::unique_ptr<Tab>> tabs;
        int currTab = 0;
        bool running = true;

        void initialize();
        void cycleWindow(int n);
        void handleInput(int key);
        void update();
        void draw();
    public:
        Client();

        // Runs the dashboard, and runs until the user quits. The main loop
        // lives here.
        void run();
};
