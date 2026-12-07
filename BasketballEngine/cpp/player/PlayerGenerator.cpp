//
// Created by william on 11/30/2026.
//

#include "PlayerGenerator.h"
std::unique_ptr<Player> PlayerGenerator::generatePlayer(const Player::Position position, int leagueId) {
    int finishing = randomStat(20, 70);
    int midrange = randomStat(30, 70);
    int threePoint = randomStat(10, 50);
    int fourPoint = randomStat(10, 30);
    int ballHandling = randomStat(10, 75);
    int passing = randomStat(10, 75);

    int physicalDefense = randomStat(30, 75);
    int perimeterDefense = randomStat(15, 50);
    int stealing = randomStat(5, 35);
    int blocking = randomStat(5, 35);
    int rebounding = randomStat(10, 40);
    int speed = randomStat(20, 80);
    int stamina = randomStat(20, 70);
    int clutch = randomStat(25, 75);
    const int consistency = randomStat(20, 50);
    int confidence = randomStat(30, 80);

    switch (position) {
        case Player::Position::PG: {
            speed += randomStat(3, 15);
            passing += randomStat(5, 20);
            midrange += randomStat(5, 20);
            threePoint += randomStat(3, 15);
            fourPoint += randomStat(0, 10);
            ballHandling += randomStat(3, 25);
            finishing += randomStat(3, 10);
            stealing += randomStat(5, 7);
            clutch += randomStat(0, 4);

        }
        case Player::Position::SG: {
            speed += randomStat(3, 15);
            passing += randomStat(5, 15);
            midrange += randomStat(5, 25);
            threePoint += randomStat(3, 20);
            fourPoint += randomStat(0, 15);
            ballHandling += randomStat(3, 18);
            finishing += randomStat(5, 15);
            clutch += randomStat(0, 9);
        }
        case Player::Position::C: {
            physicalDefense += randomStat(5, 25);
            perimeterDefense += randomStat(3, 13);
            rebounding += randomStat(7, 25);
            blocking += randomStat(3, 25);
            stealing += randomStat(3, 10);
            finishing += randomStat(5, 25);
        }
        case Player::Position::PF: {
            physicalDefense += randomStat(5, 15);
            perimeterDefense += randomStat(3, 10);
            stealing += randomStat(3, 5);
            passing += randomStat(5, 10);
            midrange += randomStat(5, 15);
            threePoint += randomStat(3, 10);
            fourPoint += randomStat(0, 5);
            ballHandling += randomStat(3, 12);
            finishing += randomStat(5, 15);
            blocking += randomStat(3, 15);
        }
        case Player::Position::SF: {
            speed += randomStat(3, 13);
            physicalDefense += randomStat(8, 15);
            perimeterDefense += randomStat(5, 20);
            stealing += randomStat(5, 15);
            passing += randomStat(5, 10);
            midrange += randomStat(5, 20);
            threePoint += randomStat(2, 10);
            ballHandling += randomStat(3, 7);
            finishing += randomStat(5, 20);
            blocking += randomStat(3, 20);
        }
    }
    const int stat[16] = {finishing, midrange, threePoint, fourPoint, ballHandling, passing, physicalDefense, perimeterDefense, stealing, blocking, rebounding, speed, stamina, clutch, consistency, confidence};
    auto stats = Attributes(stat);
    return make_unique<Player>(position, stats, leagueId);
}
