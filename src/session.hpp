#pragma once

#include <optional>
#include <random>
#include <string>
#include <vector>
#include "timer.hpp"
#include "tree.hpp"

// State shared between the tabs: the timer, the activities, and the trees grown
// so far. This is what actually gets storred.
struct Session {
    Timer timer{std::chrono::minutes(1)};
    std::vector<std::string> activities{"Study", "Work", "Read"};
    std::size_t current = 0; // index of the active activity
    std::vector<Tree> trees;
    std::optional<Tree> sapling; // still growing, there only during a session
    std::string notice; // for the status bar, until the next key press

    // Loads the trees from previous runs.
    Session();

    const std::string& activity() const { return activities[current]; }

    // Starts, pauses, or resumes. Starting plants a new sapling.
    void toggle();

    // Abandons the session along with its sapling.
    void stop();

    // Advances the timer, and saves the tree if the session is completed.
    // Returns true when it is.
    bool update();

    private:
        std::mt19937 gen{std::random_device{}()};
};
