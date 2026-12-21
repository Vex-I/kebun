#include "session.hpp"

#include <algorithm>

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
    resetTimer();
    for (const SavedTree& saved : loadTrees())
    {
        trees.emplace_back(saved.species, saved.seed, saved.activity,
                           findSpot(trees.size(), saved.seed));
        trees.back().setName(saved.name);
        trees.back().setGrownAt(saved.grownAt);
    }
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

void Session::resetTimer() {
    timer.reset();
    timer.setLength(std::chrono::minutes(
        phase == Phase::Focus ? settings.focusMinutes : settings.breakMinutes));
}

void Session::setFocusLength(int minutes) {
    settings.focusMinutes = std::clamp(minutes, 1, Settings::MAX_FOCUS);
    if (isIdle()) resetTimer();
    else notice = "The new length applies from the next session.";
    save();
}

void Session::setBreakLength(int minutes) {
    settings.breakMinutes = std::clamp(minutes, 0, Settings::MAX_BREAK);
    if (isIdle()) resetTimer();
    else notice = "The new length applies from the next session.";
    save();
}

void Session::renameTree(std::size_t index, const std::string& name) {
    if (index == trees.size() && sapling) {
        sapling->setName(name);
        return;
    }

    trees[index].setName(name);
    if (!updateTree(index, trees[index]))
        notice = "Could not save the name to ~/.kebun.";
}

void Session::toggle() {
    if (isIdle() && phase == Phase::Focus) {
        std::size_t species = gen() % allSpecies().size();
        std::uint32_t seed = gen();
        sapling.emplace(species, seed, activity(), findSpot(trees.size(), seed));
    }
    timer.toggle();
}

void Session::stop() {
    sapling.reset();
    phase = Phase::Focus;
    resetTimer();
}

Session::Event Session::update() {
    if (!timer.update()) return Event::None;

    if (phase == Phase::Break) {
        notice = "The break is over. Time to focus on " + activity() + ".";
        phase = Phase::Focus;
        resetTimer();
        return Event::BreakDone;
    }

    sapling->setGrownAt(std::time(nullptr));
    if (!saveTree(*sapling)) {
        notice = "Could not save the tree to ~/.kebun.";
    } else {
        notice = (sapling->getName().empty() ? "A new " : sapling->getName() + " the ")
                 + sapling->getSpecies() + " has grown.";
        if (settings.breakMinutes > 0) notice += " Time for a break.";
    }
    trees.push_back(std::move(*sapling));
    sapling.reset();

    if (settings.breakMinutes > 0) phase = Phase::Break;
    resetTimer();
    return Event::FocusDone;
}
