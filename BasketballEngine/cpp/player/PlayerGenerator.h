//
// Created by william on 11/30/2026.
//

#ifndef BASKETBALLENGINE_PLAYERGENERATOR_H
#define BASKETBALLENGINE_PLAYERGENERATOR_H
#include <random>

#include "Player.h"


class PlayerGenerator {
    inline static std::mt19937 rng{std::random_device{}()};
    public:
    static std::unique_ptr<Player> generatePlayer(Player::Position position, int leagueId);
    static int randomStat(const int min, const int max) {
        std::uniform_int_distribution distribution(min, max);
        return distribution(rng);
    }
    static Player::Position generateRandomPosition() {
        std::uniform_int_distribution<int> dist(
            0,
            static_cast<int>(Player::Position::C)
        );

        return static_cast<Player::Position>(dist(rng));
    }
};


#endif //BASKETBALLENGINE_PLAYERGENERATOR_H