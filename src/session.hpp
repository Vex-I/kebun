#pragma once

#include <optional>
#include <random>
#include <string>
#include <vector>
#include "storage.hpp"
#include "timer.hpp"
#include "tree.hpp"

// State shared between the tabs: the timer, the activities, and the trees grown
// so far. This is what actually gets storred.
struct Session {
    // A finished focus session is followed by a break, if breaks are on.
    enum class Phase { Focus, Break };

    // What happened when the timer ran out.
    enum class Event { None, FocusDone, BreakDone };

    Phase phase = Phase::Focus;
    Timer timer{std::chrono::minutes(25)};
    Settings settings;
    std::vector<Tree> trees;
    std::optional<Tree> sapling; // still growing, there only during a session
    std::string notice; // for the status bar, until the next key press

    // Loads the trees and settings from previous runs.
    Session();

    const std::vector<std::string>& activities() const { return settings.activities; }
    std::size_t current() const { return settings.current; }
    const std::string& activity() const { return settings.activities[settings.current]; }

    // Changing activities is saved right away. These leave a notice and do
    // nothing if they aren't allowed at the moment.
    void selectActivity(std::size_t index);
    void addActivity(const std::string& name);
    void renameActivity(std::size_t index, const std::string& name);
    void removeActivity(std::size_t index);

    // In minutes, clamped to what's allowed, and saved right away. Applies from
    // the next session if one is going.
    void setFocusLength(int minutes);
    void setBreakLength(int minutes);

    // Saved right away, or once the tree has grown for the sapling, whose index
    // comes after the grown trees. An empty name takes it away.
    void renameTree(std::size_t index, const std::string& name);

    // Starts, pauses, or resumes. Starting a focus session plants a sapling.
    void toggle();

    // Abandons the session along with its sapling, or skips the break.
    void stop();

    // Advances the timer, and saves the tree if a focus session is completed.
    Event update();

    private:
        std::mt19937 gen{std::random_device{}()};

        bool isIdle() const { return timer.getState() == Timer::State::Idle; }
        void save();
        void resetTimer(); // to the length of the current phase
};
