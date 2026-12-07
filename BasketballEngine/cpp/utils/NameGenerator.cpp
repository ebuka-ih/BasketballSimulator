//
// Created by william on 12/6/2026.
//

#include "NameGenerator.h"

#include <fstream>
#include <stdexcept>

NameGenerator::NameGenerator() : rng(std::random_device{}()) {

    auto loadFile = [](const std::string& file, std::vector<std::string>& destination) {

        std::ifstream input(file);

        if (!input.is_open()) {
            throw std::runtime_error("Failed to open file: " + file);
        }

        std::string line;

        while (std::getline(input, line)) {
            if (!line.empty()) {
                destination.push_back(line);
            }
        }
    };

    loadFile(cityFile, cityNames);
    loadFile(teamFile, teamNames);
}

std::string NameGenerator::getRandomElement(
    const std::vector<std::string>& array
) {
    if (array.empty()) {
        throw std::runtime_error("Cannot select from an empty list.");
    }

    std::uniform_int_distribution<size_t> distribution(0, array.size() - 1);
    return array[distribution(rng)];
}
std::string NameGenerator::generateUniqueTeamName() {
    std::vector<std::string> availableNames;

    for (const auto& name : teamNames) {
        if (std::ranges::find(usedTeamNames
                              ,
                              name
            ) == usedTeamNames.end()) {
            availableNames.push_back(name);
        }
    }

    if (availableNames.empty()) {
        throw std::runtime_error("No unique team names remaining.");
    }

    std::string name = getRandomElement(availableNames);

    usedTeamNames.push_back(name);

    return name;
}
std::string NameGenerator::generateCityName() {
    return getRandomElement(cityNames);
}

std::string NameGenerator::generateTeamName() {
    return generateUniqueTeamName();
}