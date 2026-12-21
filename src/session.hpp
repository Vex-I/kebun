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
    Timer timer{std::chrono::minutes(1)};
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

    // Starts, pauses, or resumes. Starting plants a new sapling.
    void toggle();

    // Abandons the session along with its sapling.
    void stop();

    // Advances the timer, and saves the tree if the session is completed.
    // Returns true when it is.
    bool update();

    private:
        std::mt19937 gen{std::random_device{}()};

        bool isIdle() const { return timer.getState() == Timer::State::Idle; }
        void save();
};
