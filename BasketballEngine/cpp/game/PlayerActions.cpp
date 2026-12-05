//
// Created by william on 11/27/2026.
//

#include "PlayerActions.h"
#include <iostream>

#include "Game.h"
#include "../loggers/ShotLogger.h"
#include "../player/Player.h"
using namespace std;
#include <random>
#include "../loggers/ShotLogger.h"
static std::mt19937 rng{std::random_device{}()};

double randomVariation(const double min, const double max) {
    std::uniform_real_distribution distribution(min, max);
    return distribution(rng);
}

PossessionLog::ShotOutcome PlayerActions::shoot(const Game& game, const Player &player, ShotLogger& logger) {
    const auto context = ShotContext {   player.getCoordinate().value(), game.getBasketCoordinate(player), 0, 0 };
    const double distance = context.getDistance();
    const ShotTrajectory trajectory = calculateTrajectory(player, context);
    const bool made = trajectory.shotMade(distance);
    logger.logShot(player, context, trajectory, made);
    if (made) {
        return PossessionLog::ShotOutcome::MADE;
    }
    return PossessionLog::ShotOutcome::MISSED;
}

ShotTrajectory PlayerActions::calculateTrajectory(const Player& player, const ShotContext& context) {
    constexpr double height = 6.0;
    const double shooting = player.getAttributes().getShootingStat(context.getShotZone()) / 100.0;
    const double consistency = player.getAttributes().getConsistency() / 100.0;
    const auto [velocity, angle] = ShotContext::calculateIdealShot(context.getDistance(), height);

    const double shootingCurve = std::pow(shooting, 0.85);

    const double minError = 2.0 + (1.0 - shootingCurve) * 25.0;
    const double maxError = 3.0 + (1.0 - shootingCurve) * 30.0;

    const double consistencyCurve = consistency;

    const double errorScale = minError + (maxError - minError) * consistencyCurve;
    std::normal_distribution distribution(0.0,errorScale / 2.75);
    const double releaseError = distribution(rng);

    const double actualRelease = angle + releaseError;

    return { velocity, actualRelease, height };
}

std::pair<double, double> PlayerActions::calculateAngleWindow(const double distance, const double velocity, const double height, const double idealAngle) {
    constexpr double ANGLE_STEP = 0.01;
    constexpr double MAX_SEARCH = 30.0;
    constexpr int MAX_ITERATIONS = static_cast<int>(MAX_SEARCH / ANGLE_STEP);

    double minAngle = idealAngle;
    double maxAngle = idealAngle;
    for (int i = 0; i <= MAX_ITERATIONS; i++) {
        const double angle = idealAngle - i * ANGLE_STEP;
        const ShotTrajectory shot (velocity, angle, height);
        if (!shot.shotMade(distance))
            break;

        minAngle = angle;
    }

    for (int i = 0; i < MAX_ITERATIONS; i++) {

        const double angle = idealAngle + i * ANGLE_STEP;
        const ShotTrajectory shot (velocity, angle, height);
        if (!shot.shotMade(distance))
            break;

        maxAngle = angle;
    }

    return { minAngle, maxAngle };
}