#pragma once

#include <string>
#include <unordered_map>
#include <random>
#include <vector>

class LSystem {
private:
    std::string axiom;
    std::unordered_map<char, std::vector<std::string>> rules;

public:
    LSystem(std::string axiom): axiom(std::move(axiom)) {}

    // A symbol can have several replacements, picked at random each time.
    void addRule(char symbol, std::string replacement);

    std::string generate(int iterations, std::mt19937& gen) const;
};
