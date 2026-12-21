#include "turtle-interpreter.hpp"


void TurtleInterpreter::interpret(const std::string& instructions) {
    for (char c : instructions) {
        switch (c) {
            case 'F': {
                Vec2 next {
                    state.position.x + stepLength * std::cos(state.angle),
                    state.position.y + stepLength * std::sin(state.angle)
                };

                branches.push_back({state.position, next});
                state.position = next;
                break;
            }

            case 'f': {
                state.position.x += stepLength * std::cos(state.angle);
                state.position.y += stepLength * std::sin(state.angle);
                break;
            }

            case '+':
                state.angle += turnAngle;
                break;

            case '-':
                state.angle -= turnAngle;
                break;

            case '[':
                stack.push(state);
                break;

            case ']':
                if (!stack.empty()) {
                    state = stack.top();
                    stack.pop();
                }
                break;
        }
    }
}

const std::vector<Branch>& TurtleInterpreter::getBranches() const {
    return branches;
}
