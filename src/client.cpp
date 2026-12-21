#include "client.hpp"

// Shorter than a second so that the displayed time never skips one.
const int TICK_MS = 200;

Client::Client() {
    tabs.push_back(std::make_unique<Dashboard>(session));
    tabs.push_back(std::make_unique<Forest>(session));
    tabs.push_back(std::make_unique<Focus>(session));
}

void Client::initialize() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    initColors();
    keypad(stdscr, TRUE);
    timeout(TICK_MS);
}

void Client::update() {
    session.update();
    tabs[currTab]->update();
}

void Client::draw() {
    erase();

    // Tab bar
    move(0, 0);
    for (int i = 0; i < static_cast<int>(tabs.size()); ++i) {
        int attributes = i == currTab ? COLOR_PAIR(PAIR_ACCENT) | A_BOLD : 0;
        attron(attributes);
        printw(" %s ", tabs[i]->name());
        attroff(attributes);
    }

    // The rest of the screen belongs to the current tab.
    if (LINES > 1) {
        WINDOW* window = derwin(stdscr, LINES - 1, COLS, 1, 0);
        if (window) {
            tabs[currTab]->draw(window);
            delwin(window);
        }
    }

    refresh();
}

void Client::cycleWindow(int n) {
    int count = static_cast<int>(tabs.size());
    currTab = (currTab + n + count) % count;
}

void Client::handleInput(int key) {
    switch (key) {
        case KEY_RESIZE: break; // redrawn on the next loop
        case '\t':       cycleWindow(1); break;
        case KEY_BTAB:   cycleWindow(-1); break;
        case 'q':        running = false; break;
        default:         tabs[currTab]->handleInput(key);
    }
}

void Client::run() {
    initialize();

    // Main Loop
    while (running) {
        update();
        draw();

        int key = getch();
        if (key != ERR) handleInput(key);
    }

    // Terminate
    endwin();
}
