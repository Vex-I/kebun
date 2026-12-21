#include "storage.hpp"

#include <algorithm>
#include <charconv>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

// Empty if there is no home directory.
static fs::path savePath(const char* name) {
    const char* home = std::getenv("HOME");
    if (!home || !*home) return {};
    return fs::path(home) / ".kebun" / name;
}

// Writes to a temporary file first, so that a crash can't leave half a file.
static bool replaceFile(const fs::path& path, const std::string& content) {
    if (path.empty()) return false;

    std::error_code error;
    fs::create_directories(path.parent_path(), error);

    fs::path temporary = path;
    temporary += ".tmp";
    std::ofstream file(temporary, std::ios::trunc);
    file << content;
    file.close();
    if (file.fail()) return false;

    fs::rename(temporary, path, error);
    return !error;
}

static bool parseTree(const std::string& line, SavedTree& tree) {
    std::istringstream fields(line);
    std::string species, seed;
    if (!std::getline(fields, species, '\t') ||
        !std::getline(fields, seed, '\t') ||
        !std::getline(fields, tree.activity, '\t')) return false;
    if (!std::getline(fields, tree.name, '\t')) tree.name.clear();

    std::string grownAt;
    tree.grownAt = 0;
    if (std::getline(fields, grownAt))
        std::from_chars(grownAt.data(), grownAt.data() + grownAt.size(), tree.grownAt);

    const char* end = seed.data() + seed.size();
    auto [parsed, error] = std::from_chars(seed.data(), end, tree.seed);
    if (error != std::errc() || parsed != end) return false;

    // Saved by name, so that species can be reordered.
    const auto& all = allSpecies();
    for (tree.species = 0; tree.species < all.size(); ++tree.species)
        if (all[tree.species].name == species) return true;
    return false;
}

static std::string formatTree(const Tree& tree) {
    std::string line = tree.getSpecies() + '\t' + std::to_string(tree.getSeed()) +
                       '\t' + tree.getActivity();
    if (!tree.getName().empty() || tree.getGrownAt())
        line += '\t' + tree.getName();
    if (tree.getGrownAt())
        line += '\t' + std::to_string(tree.getGrownAt());
    return line + '\n';
}

std::vector<SavedTree> loadTrees() {
    std::vector<SavedTree> trees;
    std::ifstream file(savePath("trees"));
    std::string line;
    SavedTree tree;
    while (std::getline(file, line))
        if (parseTree(line, tree)) trees.push_back(tree);
    return trees;
}

bool saveTree(const Tree& tree) {
    fs::path path = savePath("trees");
    if (path.empty()) return false;

    std::error_code error; // opening the file fails anyway if this does
    fs::create_directories(path.parent_path(), error);

    std::ofstream file(path, std::ios::app);
    file << formatTree(tree);
    file.close();
    return !file.fail();
}

Settings loadSettings() {
    Settings settings;
    std::vector<std::string> activities;
    std::size_t current = 0;

    std::ifstream file(savePath("settings"));
    std::string line;
    while (std::getline(file, line)) {
        std::size_t space = line.find(' ');
        if (space == std::string::npos) continue;
        std::string key = line.substr(0, space), value = line.substr(space + 1);

        if (key == "activity" && !value.empty()) {
            activities.push_back(value);
        } else if (key == "focus" || key == "break") {
            int minutes;
            auto [end, error] = std::from_chars(value.data(), value.data() + value.size(), minutes);
            if (error != std::errc()) continue;
            if (key == "focus")
                settings.focusMinutes = std::clamp(minutes, 1, Settings::MAX_FOCUS);
            else
                settings.breakMinutes = std::clamp(minutes, 0, Settings::MAX_BREAK);
        } else if (key == "current") {
            std::from_chars(value.data(), value.data() + value.size(), current);
        }
    }

    if (!activities.empty()) {
        settings.activities = std::move(activities);
        settings.current = current < settings.activities.size() ? current : 0;
    }
    return settings;
}

bool saveSettings(const Settings& settings) {
    std::ostringstream content;
    content << "focus " << settings.focusMinutes << '\n'
            << "break " << settings.breakMinutes << '\n'
            << "current " << settings.current << '\n';
    for (const auto& activity : settings.activities)
        content << "activity " << activity << '\n';
    return replaceFile(savePath("settings"), content.str());
}

bool updateTree(std::size_t index, const Tree& tree) {
    fs::path path = savePath("trees");
    std::ifstream file(path);
    std::string content, line;
    SavedTree saved;
    std::size_t count = 0;
    bool found = false;

    while (std::getline(file, line)) {
        if (parseTree(line, saved) && count++ == index) {
            content += formatTree(tree);
            found = true;
        } else {
            content += line + '\n';
        }
    }
    return found && replaceFile(path, content);
}
