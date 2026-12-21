#include "session.hpp"

#include "storage.hpp"

// Trees stand on a grid that spirals out from the center of the map, each
// nudged a little by its seed so that they don't look lined up.
static Cell findSpot(std::size_t index, std::uint32_t seed) {
    const int SPACING_X = 26, SPACING_Y = 13;

    int x = 0, y = 0;
    int dx = 1, dy = 0;
    std::size_t walked = 0;
    for (int side = 1; walked < index; ++side) {
        // Every length is walked twice before the spiral widens.
        for (int turn = 0; turn < 2; ++turn) {
            for (int i = 0; i < side && walked < index; ++i, ++walked) {
                x += dx;
                y += dy;
            }
            int previous = dx;
            dx = -dy;
            dy = previous;
        }
    }

    return {x * SPACING_X + static_cast<int>(seed % 5),
            y * SPACING_Y + static_cast<int>(seed / 5 % 3)};
}

Session::Session(): settings(loadSettings()) {
    for (const SavedTree& saved : loadTrees())
        trees.emplace_back(saved.species, saved.seed, saved.activity,
                           findSpot(trees.size(), saved.seed));
}

void Session::save() {
    if (!saveSettings(settings)) notice = "Could not save settings to ~/.kebun.";
}

void Session::selectActivity(std::size_t index) {
    if (!isIdle()) {
        notice = "Stop the timer to switch activities.";
        return;
    }
    settings.current = index;
    save();
}

void Session::addActivity(const std::string& name) {
    settings.activities.push_back(name);
    save();
}

void Session::renameActivity(std::size_t index, const std::string& name) {
    settings.activities[index] = name;
    save();
}

void Session::removeActivity(std::size_t index) {
    if (settings.activities.size() == 1) {
        notice = "There has to be at least one activity.";
        return;
    }
    if (index == settings.current && !isIdle()) {
        notice = "Stop the timer to remove the current activity.";
        return;
    }

    settings.activities.erase(settings.activities.begin() + index);
    if (index < settings.current || settings.current == settings.activities.size())
        --settings.current;
    save();
}

void Session::toggle() {
    if (isIdle()) {
        std::size_t species = gen() % allSpecies().size();
        std::uint32_t seed = gen();
        sapling.emplace(species, seed, activity(), findSpot(trees.size(), seed));
    }
    timer.toggle();
}

void Session::stop() {
    timer.reset();
    sapling.reset();
}

bool Session::update() {
    if (!timer.update()) return false;

    notice = saveTree(*sapling)
        ? "A new " + sapling->getSpecies() + " has grown."
        : "Could not save the tree to ~/.kebun.";
    trees.push_back(std::move(*sapling));
    sapling.reset();
    return true;
}
