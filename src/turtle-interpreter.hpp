#pragma once

#include <string>
#include <cmath>
#include <string>
#include <stack>
#include <vector>
#include "state.hpp"

class TurtleInterpreter {
private:
    TurtleState state;
    std::stack<TurtleState> stack;
    std::vector<Branch> branches;

    float stepLength;
    float turnAngle;

public:
    TurtleInterpreter(float length, float angle)
        : state{{0.0f, 0.0f}, -1.5707963f},
          stepLength(length),
          turnAngle(angle) {}

    void interpret(const std::string& instructions);

    const std::vector<Branch>& getBranches() const;
};
