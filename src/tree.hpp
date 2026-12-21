#pragma once

#include <cstdint>
#include <ctime>
#include <string>
#include <vector>
#include "state.hpp"

struct Species {
    struct Rule {
        char symbol;
        std::vector<std::string> replacements; // one is picked at random.
    };

    std::string name;
    std::string axiom;
    std::vector<Rule> rules;
    int iterations;
    float angle; // in degrees
};

const std::vector<Species>& allSpecies();

// A tree is fully determined by its species and seed. The whole L-system string
// is generated upfront, then revealed bit by bit as the session goes on.
class Tree {
    private:
        std::size_t species;
        std::uint32_t seed;
        std::string activity;
        std::string name; // given by the user, may be empty
        std::time_t grownAt = 0; // 0 if unknown, or not grown yet
        Cell position; // on the forest map

        std::string instructions;
        float angle; // in radians
        std::vector<Branch> branches; // of the fully grown tree

        std::vector<Branch> interpret(const std::string& string) const;

    public:
        Tree(std::size_t species, std::uint32_t seed, std::string activity,
             Cell position);

        const std::string& getSpecies() const { return allSpecies()[species].name; }
        std::uint32_t getSeed() const { return seed; }
        const std::string& getActivity() const { return activity; }
        const std::string& getName() const { return name; }
        void setName(std::string name) { this->name = std::move(name); }
        std::time_t getGrownAt() const { return grownAt; }
        void setGrownAt(std::time_t time) { grownAt = time; }

        // The name if it has one, or else the species.
        const std::string& label() const { return name.empty() ? getSpecies() : name; }
        Cell getPosition() const { return position; }

        const std::vector<Branch>& getBranches() const { return branches; }

        // Branches of the first part of the string. Progress is from 0 to 1.
        std::vector<Branch> reveal(float progress) const;
};
