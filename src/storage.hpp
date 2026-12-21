#pragma once

#include <cstdint>
#include <string>
#include <vector>
#include "tree.hpp"

// Trees are kept in ~/.kebun/trees, one per line and in the order they were
// grown, as tab separated species, seed, and activity. The rest of the tree is
// regenerated from those.
struct SavedTree {
    std::size_t species;
    std::uint32_t seed;
    std::string activity;
};

// Lines that can't be read are skipped, but left in the file.
std::vector<SavedTree> loadTrees();

// Adds a tree to the end of the file. Returns false on failure.
bool saveTree(const Tree& tree);
