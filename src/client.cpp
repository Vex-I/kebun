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
    set_escdelay(25); // so that Esc doesn't lag
}

void Client::update() {
    reapNotifications();

    // The notice already says what happened, so it doubles as the body.
    switch (session.update()) {
        case Session::Event::FocusDone:
            beep();
            notify("Focus session done", session.notice);
            break;
        case Session::Event::BreakDone:
            beep();
            notify("Break's over", session.notice);
            break;
        case Session::Event::None:
            break;
    }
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

    // The timer stays in view whichever tab is open.
    const Timer& timer = session.timer;
    if (timer.getState() != Timer::State::Idle) {
        std::string status = (session.phase == Session::Phase::Break ? "Break " : "Focus ")
                             + formatTime(timer.remaining());
        if (timer.getState() == Timer::State::Paused) status += " (paused)";
        mvaddstr(0, std::max(0, COLS - static_cast<int>(status.size()) - 1),
                 status.c_str());
    }

    // Status bar: the latest notice, or else the keys for the current tab.
    const Tab& tab = *tabs[currTab];
    if (!session.notice.empty()) {
        attron(COLOR_PAIR(PAIR_ACCENT) | A_BOLD);
        mvaddnstr(LINES - 1, 1, session.notice.c_str(), COLS - 2);
        attroff(COLOR_PAIR(PAIR_ACCENT) | A_BOLD);
    } else {
        std::string hints = tab.hints();
        if (!tab.capturesInput())
            hints += (hints.empty() ? "" : "  ") + std::string("Tab next tab  q quit");
        mvaddnstr(LINES - 1, 1, hints.c_str(), COLS - 2);
    }

    // The rest of the screen belongs to the current tab.
    if (LINES > 2) {
        WINDOW* window = derwin(stdscr, LINES - 2, COLS, 1, 0);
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
    if (key == KEY_RESIZE) return; // redrawn on the next loop
    session.notice.clear();

    if (tabs[currTab]->capturesInput()) {
        tabs[currTab]->handleInput(key);
        return;
    }

    switch (key) {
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
