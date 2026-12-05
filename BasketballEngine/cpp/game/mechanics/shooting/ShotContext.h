//
// Created by william on 11/27/2026.
//

#ifndef BASKETBALLENGINE_SHOTCONTEXT_H
#define BASKETBALLENGINE_SHOTCONTEXT_H
#include <algorithm>
#include <cmath>
#include <iostream>
#include <iterator>
#include <optional>
#include <ostream>
#include <random>

#include "IdealShot.h"
#include "../models/enums/ShotZone.h"
#include "../../grid/Coordinate.h"

struct ShotContext {

    Coordinate releasePosition;
    Coordinate targetPosition;

    double fatigue;
    double pressure;

    [[nodiscard]] double getDistance() const {
        return std::hypot(targetPosition.x - releasePosition.x, targetPosition.y - releasePosition.y);
    }
    [[nodiscard]] ShotZone getShotZone() const {
        const double distance = getDistance();

        if (distance <= 5.0) return ShotZone::CLOSE_RANGE;
        if (distance <= 15.0) return ShotZone::MID_RANGE;
        if (distance <= 24.0) return ShotZone::DEEP_TWO;
        if (distance < 30.0) return ShotZone::THREE_POINT;
        if (distance < 35.0) return ShotZone::DEEP_THREE;
        if (distance <= 40.0) return ShotZone::FOUR_POINT;

        return ShotZone::DEEP_FOUR;
    }
    static IdealShot calculateIdealShot(const double distance, const double releaseHeight) {
        constexpr double HOOP_HEIGHT = 10.0;
        const double heightDifference = HOOP_HEIGHT - releaseHeight;
        constexpr double PI = 3.14159265358979323846;
        constexpr double GRAVITY = 32.174;

        const double minAngle = atan2(2.0 * heightDifference, distance) * 180.0 / PI + 2.0;

        const double angleDegrees = std::clamp(minAngle  + 20.0 * (1.0 - exp(-distance / 15.0)), minAngle,90.0);

        const double angleRadians = angleDegrees * PI / 180.0;

        const double denominator = 2.0 * std::pow(std::cos(angleRadians), 2.0) * (distance * std::tan(angleRadians) - heightDifference);

        const double velocity = std::sqrt((GRAVITY * distance * distance) / denominator);

        return IdealShot(velocity, angleDegrees);
    }
    [[nodiscard]] double calculateIdealVelocity() const {
        constexpr double GRAVITY = 32.174;
        const double distance = getDistance();
        double numerator = GRAVITY * (distance * distance);
        return 20.0 + distance * 0.45;
    }
};

#endif //BASKETBALLENGINE_SHOTCONTEXT_H