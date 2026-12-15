#include <vector>
#include <algorithm>
#include <memory>
#include <random>
#include <array>
#include <curses.h>

// A tree consists of nodes that can split into three direction. It is step
// based, and each step will grow the tree by one node. At some point after
// cutoff, a growth within a branch would end in a leaf, at which point that
// branch can't grow no further. The branch that could 'split' are random;y
// assigned.

enum class Direction {
    Left,
    Middle,
    Right,
};

struct Node {
    int canSplit = 0;
    int isLeaf = 0;
    Direction direction = Direction::Middle; 
    std::array<std::unique_ptr<Node>, 2> next;
    std::mt19937 gen{std::random_device{}()};

    int grow(Direction newDir, int canSplitNext) {
        if(!next[0]) {
            next[0] = std::make_unique<Node>(canSplitNext, 1, direction);
            this->isLeaf = 0;
        } else if (canSplit && newDir != direction) {
            this->canSplit = 0;
            next[1] = std::make_unique<Node>(canSplitNext, 1, newDir); 
        }
        return 0;
    }

    Node(int canSplit, int isLeaf, Direction direction) {
        this->canSplit = canSplit;
        this->isLeaf= isLeaf;
        this->direction= direction;
    }

    Direction getBranchDir() {
        std::uniform_int_distribution<int> id(1,2);
        return static_cast<Direction>(((static_cast<int>(direction) + id(gen)) % 3));
    }

    Node* getRandomBranch() {
        std::uniform_int_distribution<int> id(0, 1);
        int branch = id(gen);
        if(next[branch]) {
            return next[branch].get();
        }

        return next[(branch+1) % 2].get();
    }
};

class Tree {
    private:
        // Steps taken at which points there can be no more growth at that
        // branch. If hit, then the step does not produce any changes.
        int leafCuttoff;

        // Each individual node chance to be able to split
        float splitChance;

        std::unique_ptr<Node> root;

        // When traversing a node, how likely it is that if it can split, it
        // would be chosen. Higher number tends to grow more branches.
        float heightFactor;

        std::mt19937 gen{std::random_device{}()};

        Node *getNode() {
            int steps = 0;
            Node *next = root.get();
            Node *curr;
            while (next) {
                curr = next;
                if(steps >= leafCuttoff) break;
                steps++;
                std::uniform_real_distribution<float> rd(0.0, 1.0);
                if (heightFactor > rd(gen) && next->canSplit) {
                    curr = next;
                    break;
                }
                next = next->getRandomBranch();
            }
            return curr;
        }

    public:
        int step() {
            std::uniform_real_distribution<float> rd(0.0, 1.0);
            int splitNext = 0;
            if(splitChance > rd(gen)) splitNext = 1;
            Node* node = getNode();
            auto dir = node->getBranchDir();
            return node->grow(dir, splitNext);
        }

        Tree(int leafCuttoff, float splitChance, float heightFactor) {
            this->root = std::make_unique<Node>(0, 1, Direction::Middle);
            this->leafCuttoff = leafCuttoff;
            this->splitChance = splitChance;
            this->heightFactor = heightFactor;
        }

        const Node* getRoot() const {
            return root.get();
        }
};


enum { PAIR_TRUNK = 1, PAIR_LEAF, PAIR_BUD, PAIR_HUD };

struct Stats {
    int nodes = 0;
    int depth = 0;
};

// Node::getBranchDir can produce values 3 and 4 (see the notes), so wrap the
// direction into 0..2 before using it.
static int dirIndex(Direction d) { return ((static_cast<int>(d) % 3) + 3) % 3; }

// Each node sits one row above its parent: Left goes up-left, Middle straight
// up, Right up-right.
static void drawNode(const Node *n, int y, int x, int depth, Stats &s) {
    if (!n) return;
    s.nodes++;
    s.depth = std::max(s.depth, depth);

    bool leaf = !n->next[0] && !n->next[1];
    int maxY, maxX;
    getmaxyx(stdscr, maxY, maxX);
    if (y >= 1 && y < maxY - 1 && x >= 0 && x < maxX) {
        int pair;
        chtype ch;
        if (leaf) {
            pair = PAIR_LEAF;
            ch = '@';
        } else {
            pair = n->canSplit ? PAIR_BUD : PAIR_TRUNK;
            static const chtype glyph[3] = {'\\', '|', '/'};
            ch = glyph[dirIndex(n->direction)];
        }
        mvaddch(y, x, ch | COLOR_PAIR(pair) | (leaf ? A_BOLD : 0));
    }

    for (const auto &child : n->next) {
        if (!child) continue;
        static const int dx[3] = {-1, 0, 1};
        drawNode(child.get(), y - 1, x + dx[dirIndex(child->direction)],
                 depth + 1, s);
    }
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    if (has_colors()) {
        start_color();
        use_default_colors();
        init_pair(PAIR_TRUNK, COLOR_YELLOW, -1);
        init_pair(PAIR_LEAF, COLOR_GREEN, -1);
        init_pair(PAIR_BUD, COLOR_MAGENTA, -1);
        init_pair(PAIR_HUD, COLOR_CYAN, -1);
    }

    const int leafCutoff = std::max(5, LINES - 4);
    const float splitChance = 0.15f;
    const float heightFactor = 0.15f;

    auto tree = std::make_unique<Tree>(leafCutoff, splitChance, heightFactor);
    long steps = 0;
    int delayMs = 50;
    bool paused = false;

    for (;;) {
        int ch = getch();
        if (ch == 'q' || ch == 'Q') break;
        if (ch == ' ') paused = !paused;
        if (ch == '+' || ch == '=') delayMs = std::max(1, delayMs / 2);
        if (ch == '-') delayMs = std::min(2000, delayMs * 2);
        if (ch == 'r' || ch == 'R') {
            tree = std::make_unique<Tree>(leafCutoff, splitChance, heightFactor);
            steps = 0;
        }
        if (ch == 's' && paused) { tree->step(); steps++; }

        if (!paused) { tree->step(); steps++; }

        erase();
        Stats s;
        drawNode(tree->getRoot(), LINES - 2, COLS / 2, 0, s);
        mvhline(LINES - 1, 0, '=' | COLOR_PAIR(PAIR_TRUNK), COLS);

        attron(COLOR_PAIR(PAIR_HUD));
        mvprintw(0, 0, "step %ld  nodes %d  depth %d/%d  delay %dms %s",
                 steps, s.nodes, s.depth, leafCutoff, delayMs,
                 paused ? "[paused]" : "");
        mvprintw(0, std::max(0, COLS - 44),
                 "q quit  space pause  s step  +/- speed  r reset");
        attroff(COLOR_PAIR(PAIR_HUD));

        refresh();
        napms(delayMs);
    }

    endwin();
    return 0;
}
