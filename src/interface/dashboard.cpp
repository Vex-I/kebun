#include "dashboard.hpp"

#include <algorithm>
#include <charconv>
#include "widgets.hpp"
#include "../renderer.hpp"
#include "../theme.hpp"

namespace {
    // Start/pause/resume, stop, focus length, and break length.
    enum Control { TOGGLE, STOP, FOCUS_LENGTH, BREAK_LENGTH, CONTROL_COUNT };
    const int TIMER_HEIGHT = 9;

    std::string controlLabel(int control, const Session& session) {
        bool isBreak = session.phase == Session::Phase::Break;
        switch (control) {
            case TOGGLE:
                switch (session.timer.getState()) {
                    case Timer::State::Running: return "Pause";
                    case Timer::State::Paused:  return "Resume";
                    default: return isBreak ? "Start break" : "Start focus";
                }
            case STOP:
                return isBreak ? "Skip break" : "Stop";
            case FOCUS_LENGTH:
                return "Focus length  " + std::to_string(session.settings.focusMinutes) + " min";
            default:
                return "Break length  " + (session.settings.breakMinutes
                    ? std::to_string(session.settings.breakMinutes) + " min" : std::string("off"));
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
    } else if (controlCursor == TOGGLE) {
        session.toggle();
    } else if (controlCursor == STOP) {
        session.stop();
    } else if (controlCursor == FOCUS_LENGTH) {
        prompt = Prompt::FocusLength;
        input.open("Focus length in minutes", "", true);
    } else {
        prompt = Prompt::BreakLength;
        input.open("Break length in minutes, 0 for none", "", true);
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
    } else {
        int minutes;
        const std::string& value = input.value();
        auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), minutes);
        if (error != std::errc()) minutes = 1000; // far too long, gets clamped

        if (finished == Prompt::FocusLength) session.setFocusLength(minutes);
        else session.setBreakLength(minutes);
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

    if (pane == Pane::Controls && controlCursor >= FOCUS_LENGTH) {
        int change = key == '+' || key == '=' ? 1 : key == '-' ? -1 : 0;
        if (controlCursor == FOCUS_LENGTH && change)
            session.setFocusLength(session.settings.focusMinutes + change);
        else if (change)
            session.setBreakLength(session.settings.breakMinutes + change);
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
        case Prompt::Add: case Prompt::Rename:
        case Prompt::FocusLength: case Prompt::BreakLength:
            return input.line();
        case Prompt::Remove:
            return "Remove " + session.activities()[activityCursor] +
                   "? Trees keep their activity.  y yes  any other key no";
        case Prompt::None: break;
    }

    if (pane == Pane::Activities)
        return "j/k move  Enter pick  a add  r rename  x remove  l controls";
    return "j/k move  Enter press  +/- adjust length  h activities";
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

    std::string title = session.phase == Session::Phase::Break
        ? "Break" : "Focus: " + session.activity();
    mvwaddnstr(window, 1, 2, title.c_str(), getmaxx(window) - 4);

    wattron(window, COLOR_PAIR(PAIR_ACCENT) | A_BOLD);
    mvwaddstr(window, 2, 2, formatTime(timer.remaining()).c_str());
    wattroff(window, COLOR_PAIR(PAIR_ACCENT) | A_BOLD);

    // Progress bar after the time.
    int barWidth = getmaxx(window) - 12;
    if (barWidth > 0) {
        int filled = static_cast<int>(timer.progress() * barWidth);
        mvwaddch(window, 2, 8, '[');
        for (int i = 0; i < barWidth; ++i) waddch(window, i < filled ? '#' : '.');
        waddch(window, ']');
    }

    for (int i = 0; i < CONTROL_COUNT; ++i)
        drawItem(window, 4 + i, controlLabel(i, session), focused && controlCursor == i);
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
