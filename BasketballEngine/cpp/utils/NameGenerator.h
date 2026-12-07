//
// Created by william on 12/6/2026.
//

#ifndef BASKETBALLENGINE_NAMEGENERATOR_H
#define BASKETBALLENGINE_NAMEGENERATOR_H
#include <random>
#include <string>


class NameGenerator {


    std::vector<std::string> teamNames;
    std::vector<std::string> usedTeamNames;
    std::vector<std::string> cityNames;
    std::mt19937 rng;
    const std::string cityFile = R"(C:\Users\william\OneDrive\Documents\BasketballSimulator\BasketballEngine\cpp\names\cities.txt)";
    const std::string teamFile = R"(C:\Users\william\OneDrive\Documents\BasketballSimulator\BasketballEngine\cpp\names\teams.txt)";

    std::string getRandomElement(const std::vector<std::string>& array);
public:
    NameGenerator();

    std::string generateCityName();
    std::string generateTeamName();
    std::string generateUniqueTeamName();
};


#endif //BASKETBALLENGINE_NAMEGENERATOR_H