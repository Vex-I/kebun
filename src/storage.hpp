#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "tree.hpp"

// Everything is kept in plain text under ~/.kebun.
//
// Trees are kept in ~/.kebun/trees, one per line and in the order they were
// grown, as tab separated species, seed, activity, name, and when it was grown in
// seconds since the epoch. The last two may be left out. The rest of the tree
// is regenerated from those.
struct SavedTree {
    std::size_t species;
    std::uint32_t seed;
    std::string activity;
    std::string name;
    std::time_t grownAt = 0;
};

// Lines that can't be read are skipped, but left in the file.
std::vector<SavedTree> loadTrees();

// Adds a tree to the end of the file. Returns false on failure.
bool saveTree(const Tree& tree);

// Rewrites the index-th tree, counting only the lines that can be read, as
// loadTrees() does. Returns false on failure.
bool updateTree(std::size_t index, const Tree& tree);

// Kept in ~/.kebun/settings, one "key value" per line. Unknown keys are ignored.
struct Settings {
    static constexpr int MAX_FOCUS = 180, MAX_BREAK = 60; // minutes

    int focusMinutes = 25;
    int breakMinutes = 5; // none if 0
    std::vector<std::string> activities{"Study", "Work", "Read"};
    std::size_t current = 0; // index of the active activity
};

// The defaults if there is no file yet.
Settings loadSettings();

// Replaces the whole file. Returns false on failure.
bool saveSettings(const Settings& settings);
