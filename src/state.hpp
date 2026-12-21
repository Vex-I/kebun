#pragma once

struct Vec2 {
    float x, y;
};

// A position on the forest map, in terminal cells.
struct Cell {
    int x, y;
};

struct TurtleState {
    Vec2 position;
    float angle;
};

struct Branch {
    Vec2 start;
    Vec2 end;
};
