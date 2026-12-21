#include "tree.hpp"

#include <algorithm>
#include <random>
#include "l-system.hpp"
#include "turtle-interpreter.hpp"

const std::vector<Species>& allSpecies() {
    static const std::vector<Species> species = {
        {"Oak", "FX",
         {{'X', {"F[+X][-X]FX", "F[-X]F[+X]X", "F[+X]F[-X]"}}},
         4, 32.0f},
        {"Pine", "FFX",
         {{'X', {"[+F][-F]FX", "[-F][+F]FX", "[+FF][-FF]FX"}}},
         9, 60.0f},
        {"Birch", "FFX",
         {{'X', {"F[+X]F[-X]+X", "F[-X]F[+X]-X"}}, {'F', {"F", "FF"}}},
         4, 20.0f},
        {"Willow", "FFFX",
         {{'X', {"[+FY][-FY]F[+FY][-FY]X", "[+FY]F[-FY]X"}},
          {'Y', {"+FY", "FY"}}},
         5, 40.0f},
        {"Shrub", "X",
         {{'X', {"[+FX][-FX]", "[+FX]FX", "[-FX]FX", "[+FX][-FX]FX"}}},
         5, 25.0f},
    };
    return species;
}

Tree::Tree(std::size_t species, std::uint32_t seed, std::string activity,
           Cell position)
    : species(species), seed(seed), activity(std::move(activity)),
      position(position) {
    const Species& kind = allSpecies()[species];
    std::mt19937 gen(seed);

    // Up to 5 degrees off, add further randomization.
    float degrees = kind.angle + (static_cast<int>(gen() % 101) - 50) / 10.0f;
    angle = degrees * 3.14159265f / 180.0f;

    LSystem system(kind.axiom);
    for (const auto& rule : kind.rules)
        for (const auto& replacement : rule.replacements)
            system.addRule(rule.symbol, replacement);

    instructions = system.generate(kind.iterations, gen);
    branches = interpret(instructions);
}

std::vector<Branch> Tree::interpret(const std::string& string) const {
    TurtleInterpreter turtle(1.0f, angle);
    turtle.interpret(string);
    return turtle.getBranches();
}

std::vector<Branch> Tree::reveal(float progress) const {
    progress = std::clamp(progress, 0.0f, 1.0f);
    auto length = static_cast<std::size_t>(progress * instructions.size());
    return interpret(instructions.substr(0, length));
}
