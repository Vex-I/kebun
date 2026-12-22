#include "forest.hpp"

#include <algorithm>
#include <ctime>
#include "widgets.hpp"
#include "../renderer.hpp"
#include "../theme.hpp"

namespace {
    // Size of a tree on the map. A tree's position is its top left corner.
    const int TREE_WIDTH = 21;
    const int TREE_HEIGHT = 10;

    const int STEP_X = 4;
    const int STEP_Y = 2;
}

int Forest::count() const {
    return static_cast<int>(session.trees.size()) + (session.sapling ? 1 : 0);
}

bool Forest::isGrowing(int index) const {
    return index == static_cast<int>(session.trees.size());
}

const Tree& Forest::at(int index) const {
    return isGrowing(index) ? *session.sapling : session.trees[index];
}

void Forest::moveCursor(int n) {
    cursor = std::clamp(cursor + n, 0, std::max(0, count() - 1));
    following = true;
}

void Forest::moveCamera(int x, int y) {
    camera.x += x * STEP_X;
    camera.y += y * STEP_Y;
    following = false;
}

void Forest::handleInput(int key) {
    if (input.isOpen()) {
        // An empty name is fine, it takes the name away.
        if (input.handleInput(key) == TextInput::Result::Done && cursor < count())
            session.renameTree(cursor, input.value());
        return;
    }

    switch (key) {
        case 'r':
            if (count() > 0) input.open("Name", at(cursor).getName());
            break;
        case 'j': case KEY_DOWN: moveCursor(1); break;
        case 'k': case KEY_UP:   moveCursor(-1); break;
        case '\n': case '\r': case KEY_ENTER:
            detailed = !detailed && count() > 0;
            break;
        case 27: case KEY_BACKSPACE: case 127: // Esc
            detailed = false;
            break;
    }
    if (detailed) return; // the map stays put while looking closer

    switch (key) {
        case 'c': moveCursor(0); break;
        case 'w': moveCamera(0, -1); break;
        case 'a': moveCamera(-1, 0); break;
        case 's': moveCamera(0, 1); break;
        case 'd': moveCamera(1, 0); break;
    }
}

void Forest::update() {
    // The sapling is gone if its session is stopped.
    cursor = std::clamp(cursor, 0, std::max(0, count() - 1));
    if (count() == 0) detailed = false;

    if (following && count() > 0) {
        Cell position = at(cursor).getPosition();
        camera = {position.x + TREE_WIDTH / 2, position.y + TREE_HEIGHT / 2};
    }
}

void Forest::drawList(WINDOW* window) const {
    drawFrame(window, "Trees", true);

    if (count() == 0) {
        drawItem(window, 1, "No trees yet.", false);
        return;
    }

    int rows = getmaxy(window) - 2;
    int first = std::max(0, cursor - rows + 1);
    for (int i = first; i < count() && i < first + rows; ++i) {
        const Tree& tree = at(i);
        std::string text = std::to_string(i + 1) + " " + tree.label();
        if (!tree.getName().empty()) text += " (" + tree.getSpecies() + ")";
        text += ", " + (isGrowing(i) ? std::string("growing") : tree.getActivity());
        drawItem(window, i - first + 1, text, i == cursor);
    }
}

void Forest::drawMap(WINDOW* window) const {
    int height, width;
    getmaxyx(window, height, width);
    ASCIIRenderer renderer(TREE_WIDTH, TREE_HEIGHT);

    for (int i = 0; i < count(); ++i) {
        const Tree& tree = at(i);
        int x = tree.getPosition().x - camera.x + width / 2;
        int y = tree.getPosition().y - camera.y + height / 2;

        // One more row for the label.
        if (x + TREE_WIDTH <= 0 || x >= width || y + TREE_HEIGHT < 0 || y >= height)
            continue;

        if (isGrowing(i))
            renderer.render(tree.reveal(session.timer.progress()), tree.getBranches());
        else
            renderer.render(tree.getBranches());

        int attributes = COLOR_PAIR(PAIR_ACCENT) | (i == cursor ? A_BOLD : 0);
        wattron(window, attributes);
        renderer.display(window, y, x);
        wattroff(window, attributes);

        if (i == cursor) {
            const std::string& label = tree.label();
            int labelX = x + (TREE_WIDTH - static_cast<int>(label.size())) / 2;
            for (std::size_t c = 0; c < label.size(); ++c)
                mvwaddch(window, y + TREE_HEIGHT, labelX + static_cast<int>(c), label[c]);
        }
    }
}

void Forest::drawInfo(WINDOW* window) const {
    const Tree& tree = at(cursor);
    drawFrame(window, "Tree", true);

    std::string grown = "unknown";
    if (isGrowing(cursor)) {
        int percent = static_cast<int>(session.timer.progress() * 100);
        grown = "growing, " + std::to_string(percent) + "%";
    } else if (tree.getGrownAt()) {
        char text[32];
        std::time_t when = tree.getGrownAt();
        std::tm local = *std::localtime(&when);
        std::strftime(text, sizeof text, "%Y-%m-%d %H:%M", &local);
        grown = text;
    }

    const std::pair<const char*, std::string> rows[] = {
        {"Name", tree.getName().empty() ? "none, r to name" : tree.getName()},
        {"Species", tree.getSpecies()},
        {"Activity", tree.getActivity()},
        {"Grown", grown},
        {"Seed", std::to_string(tree.getSeed())},
        {"Branches", std::to_string(tree.getBranches().size())},
    };

    // Values go beside their labels, or below them if the panel is narrow.
    int width = getmaxx(window) - 4, bottom = getmaxy(window) - 1;
    bool narrow = width < 22;
    int valueX = narrow ? 4 : 12;
    int y = 1;
    for (const auto& [label, value] : rows) {
        if (y + narrow >= bottom) return;
        mvwaddnstr(window, y, 2, label, width);
        if (narrow) ++y;
        mvwaddnstr(window, y++, valueX, value.c_str(), std::max(0, width + 2 - valueX));
    }

    std::string position = "Tree " + std::to_string(cursor + 1) + " of " +
                           std::to_string(count());
    if (y + 1 < bottom) mvwaddnstr(window, y + 1, 2, position.c_str(), width);
}

void Forest::drawCloseUp(WINDOW* window) const {
    const Tree& tree = at(cursor);
    ASCIIRenderer renderer(getmaxx(window), getmaxy(window));
    if (isGrowing(cursor))
        renderer.render(tree.reveal(session.timer.progress()), tree.getBranches());
    else
        renderer.render(tree.getBranches());

    wattron(window, COLOR_PAIR(PAIR_ACCENT));
    renderer.display(window, 0, 0);
    wattroff(window, COLOR_PAIR(PAIR_ACCENT));
}

void Forest::draw(WINDOW* window) {
    if (!checkSize(window)) return;

    int height, width;
    getmaxyx(window, height, width);

    int side = width / 3;
    WINDOW* list = derwin(window, height, side, 0, 0);
    WINDOW* frame = derwin(window, height, width - side, 0, side);
    WINDOW* map = derwin(window, height - 2, width - side - 2, 1, side + 1);

    if (detailed) {
        if (list) drawInfo(list);
        if (frame) drawFrame(frame, at(cursor).label().c_str(), false);
        if (map) drawCloseUp(map);
    } else {
        if (list) drawList(list);
        if (frame) drawFrame(frame, "Map", false);
        if (map) drawMap(map);
    }

    for (WINDOW* panel : {list, map, frame})
        if (panel) delwin(panel);
}
