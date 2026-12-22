#include "theme.hpp"

namespace {

    const short BACKGROUND = 234; // dark gray
    const short FOREGROUND = 251; // light gray
    const short ACCENT = 84;     // green
    const short TRUNK = 0;
    const short LEAF = 154;

    bool manyColors = false;
}

void initColors() {
    if (!has_colors()) return;
    start_color();

    manyColors = COLORS >= 256;
    if (manyColors) {
        init_pair(PAIR_NORMAL, FOREGROUND, BACKGROUND);
        init_pair(PAIR_ACCENT, ACCENT, BACKGROUND);
        init_pair(PAIR_TRUNK, TRUNK, BACKGROUND);
        init_pair(PAIR_LEAF, LEAF, BACKGROUND);
    } else {
        use_default_colors();
        init_pair(PAIR_NORMAL, -1, -1);
        init_pair(PAIR_ACCENT, COLOR_GREEN, -1);
    }

    bkgd(COLOR_PAIR(PAIR_NORMAL));
}
