//
// Created by william on 12/3/2026.
//

#include "League.h"

#include <iostream>

#include "../season/Season.h"

bool League::addTeam(const int teamId) {
    if (teamId < 0) {
        return false;
    }
    if (hasTeam(teamId)) {
        return false;
    }
    teams.push_back(teamId);
    return true;
}

bool League::removeTeam(const int teamId) {
    if (teamId < 0) {
        return false;
    }

    const auto it = std::ranges::find(teams,teamId);
    if (it == teams.end()) {
        return false;
    }
    teams.erase(it);
    return true;
}

bool League::hasTeam(const int teamId) const {
    return teamId >= 0 && std::ranges::find(teams,teamId) != teams.end();
}
Season* League::createSeason() {
    const int seasonId = static_cast<int>(seasons.size());
    const int year = seasons.empty() ? 2000 : seasons.back()->getStartYear() + 1;
    auto season = std::make_unique<Season>(seasonId, year);
    seasons.push_back(std::move(season));
    return seasons.back().get();
}

const Season* League::getSeason(int seasonId) const {
    const auto it = std::ranges::find_if(seasons, [seasonId](const std::unique_ptr<Season>& season) {
        return season->getId() == seasonId;
    });
    if (it == seasons.end()) {
        return nullptr;
    }
    return it->get();
}

const Season* League::getCurrentSeason() const {
    if (seasons.empty()) {
        return nullptr;
    }
    return seasons.back().get();
}
bool League::startCurrentSeason() const {
    if (seasons.empty()) {
        return false;
    }
    Season* season = seasons.back().get();

    if (season == nullptr) {
        return false;
    }

    return season->startSeason();
}
League::~League() = default;
