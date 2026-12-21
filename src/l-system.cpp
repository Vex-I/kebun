#include "l-system.hpp"

void LSystem::addRule(char symbol, std::string replacement) {
    rules[symbol].push_back(std::move(replacement));
}

std::string LSystem::generate(int iterations, std::mt19937& gen) const {
    std::string current = axiom;

    for (int i = 0; i < iterations; ++i) {
        std::string next;

        for (char c : current) {
            auto it = rules.find(c);

            if (it != rules.end()) {
                next += it->second[gen() % it->second.size()];
            } else {
                next += c;
            }
        }

        current = std::move(next);
    }

    return current;
}
