#include "dashboard.hpp"

#include <algorithm>
#include "widgets.hpp"
#include "../renderer.hpp"
#include "../theme.hpp"

namespace {
    const int CONTROL_COUNT = 2; // start/pause/resume, and stop
    const int TIMER_HEIGHT = 8;

    const char* toggleLabel(Timer::State state) {
        switch (state) {
            case Timer::State::Running: return "Pause";
            case Timer::State::Paused:  return "Resume";
            default:                    return "Start";
        }
    }
}

void Dashboard::moveCursor(int n) {
    if (pane == Pane::Activities) {
        int last = static_cast<int>(session.activities().size()) - 1;
        activityCursor = std::clamp(activityCursor + n, 0, last);
    } else {
        controlCursor = std::clamp(controlCursor + n, 0, CONTROL_COUNT - 1);
    }
}

void Dashboard::activate() {
    if (pane == Pane::Activities) {
        session.selectActivity(activityCursor);
    } else if (controlCursor == 0) {
        session.toggle();
    } else {
        session.stop();
    }
}

void Dashboard::handlePrompt(int key) {
    if (prompt == Prompt::Remove) {
        if (key == 'y') session.removeActivity(activityCursor);
        prompt = Prompt::None;
        moveCursor(0); // the list may be shorter now
        return;
    }

    TextInput::Result result = input.handleInput(key);
    if (result == TextInput::Result::Editing) return;
    Prompt finished = prompt;
    prompt = Prompt::None;
    if (result == TextInput::Result::Cancelled || input.value().empty()) return;

    if (finished == Prompt::Add) {
        session.addActivity(input.value());
        activityCursor = static_cast<int>(session.activities().size()) - 1;
    } else if (finished == Prompt::Rename) {
        session.renameActivity(activityCursor, input.value());
    }
}

void Dashboard::handleInput(int key) {
    if (prompt != Prompt::None) {
        handlePrompt(key);
        return;
    }

    if (pane == Pane::Activities) {
        switch (key) {
            case 'a':
                prompt = Prompt::Add;
                input.open("New activity");
                return;
            case 'r':
                prompt = Prompt::Rename;
                input.open("Rename to", session.activities()[activityCursor]);
                return;
            case 'x':
                prompt = Prompt::Remove;
                return;
        }
    }

    switch (key) {
        case 'h': case KEY_LEFT:  pane = Pane::Activities; break;
        case 'l': case KEY_RIGHT: pane = Pane::Controls; break;
        case 'j': case KEY_DOWN:  moveCursor(1); break;
        case 'k': case KEY_UP:    moveCursor(-1); break;
        case ' ': case '\n': case '\r': case KEY_ENTER: activate(); break;
    }
}

std::string Dashboard::hints() const {
    switch (prompt) {
        case Prompt::Add: case Prompt::Rename: return input.line();
        case Prompt::Remove:
            return "Remove " + session.activities()[activityCursor] +
                   "? Trees keep their activity.  y yes  any other key no";
        case Prompt::None: break;
    }

    if (pane == Pane::Activities)
        return "j/k move  Enter pick  a add  r rename  x remove  l controls";
    return "j/k move  Enter press  h activities";
}

void Dashboard::drawActivities(WINDOW* window) const {
    bool focused = pane == Pane::Activities;
    drawFrame(window, "Activities", focused);

    int count = static_cast<int>(session.activities().size());
    for (int i = 0; i < count && i < getmaxy(window) - 2; ++i) {
        bool active = i == static_cast<int>(session.current());
        drawItem(window, i + 1, (active ? "* " : "  ") + session.activities()[i],
                 focused && i == activityCursor);
    }
}

void Dashboard::drawTimer(WINDOW* window) const {
    bool focused = pane == Pane::Controls;
    const Timer& timer = session.timer;
    drawFrame(window, "Timer", focused);

    mvwaddnstr(window, 1, 2, session.activity().c_str(), getmaxx(window) - 4);
    wattron(window, COLOR_PAIR(PAIR_ACCENT) | A_BOLD);
    mvwaddstr(window, 2, 2, formatTime(timer.remaining()).c_str());
    wattroff(window, COLOR_PAIR(PAIR_ACCENT) | A_BOLD);

    drawItem(window, 4, toggleLabel(timer.getState()), focused && controlCursor == 0);
    drawItem(window, 5, "Stop", focused && controlCursor == 1);
}

void Dashboard::drawForest(WINDOW* window) const {
    drawFrame(window, "Forest", false);

    mvwprintw(window, 1, 2, "Trees: %zu", session.trees.size());

    // The rest of the panel shows the growing tree, or else the latest one.
    ASCIIRenderer renderer(getmaxx(window) - 2, getmaxy(window) - 3);
    if (session.sapling)
        renderer.render(session.sapling->reveal(session.timer.progress()),
                        session.sapling->getBranches());
    else if (!session.trees.empty())
        renderer.render(session.trees.back().getBranches());

    wattron(window, COLOR_PAIR(PAIR_ACCENT));
    renderer.display(window, 2, 1);
    wattroff(window, COLOR_PAIR(PAIR_ACCENT));
}

void Dashboard::draw(WINDOW* window) {
    if (!checkSize(window)) return;

    int height, width;
    getmaxyx(window, height, width);

    int side = width / 3;
    WINDOW* activities = derwin(window, height, side, 0, 0);
    WINDOW* timer = derwin(window, TIMER_HEIGHT, width - side, 0, side);
    WINDOW* forest = derwin(window, height - TIMER_HEIGHT, width - side,
                            TIMER_HEIGHT, side);

    if (activities) drawActivities(activities);
    if (timer) drawTimer(timer);
    if (forest) drawForest(forest);

    for (WINDOW* panel : {activities, timer, forest})
        if (panel) delwin(panel);
}
