#include "storage.hpp"

#include <charconv>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

// Empty if there is no home directory.
static fs::path savePath() {
    const char* home = std::getenv("HOME");
    if (!home || !*home) return {};
    return fs::path(home) / ".kebun" / "trees";
}

static bool parseTree(const std::string& line, SavedTree& tree) {
    std::istringstream fields(line);
    std::string species, seed;
    if (!std::getline(fields, species, '\t') ||
        !std::getline(fields, seed, '\t') ||
        !std::getline(fields, tree.activity)) return false;

    const char* end = seed.data() + seed.size();
    auto [parsed, error] = std::from_chars(seed.data(), end, tree.seed);
    if (error != std::errc() || parsed != end) return false;

    // Saved by name, so that species can be reordered.
    const auto& all = allSpecies();
    for (tree.species = 0; tree.species < all.size(); ++tree.species)
        if (all[tree.species].name == species) return true;
    return false;
}

std::vector<SavedTree> loadTrees() {
    std::vector<SavedTree> trees;
    std::ifstream file(savePath());
    std::string line;
    SavedTree tree;
    while (std::getline(file, line))
        if (parseTree(line, tree)) trees.push_back(tree);
    return trees;
}

bool saveTree(const Tree& tree) {
    fs::path path = savePath();
    if (path.empty()) return false;

    std::error_code error; // opening the file fails anyway if this does
    fs::create_directories(path.parent_path(), error);

    std::ofstream file(path, std::ios::app);
    file << tree.getSpecies() << '\t' << tree.getSeed() << '\t'
         << tree.getActivity() << '\n';
    file.close();
    return !file.fail();
}
