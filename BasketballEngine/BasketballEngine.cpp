#include "BasketballEngine.h"

#include <iostream>
#include <ostream>

#include "cpp/league/League.h"
#include "cpp/season/Season.h"

bool BasketballEngine::initialize() {
    if (!manager.initialize()) {
        return false;
    }
    bool a = createLeague();
    return true;
}

bool BasketballEngine::createLeague() {
    auto league = std::make_unique<League>("bananas");
    if (!leagueRepository.save(*league)) {
        return false;
    }
    activeLeague = std::move(league);
    return true;
}
bool BasketballEngine::createSeason() const {
    const auto highestYear =
    manager.getHighestSeasonYear();
    cout << "SEASON YEAR: " << highestYear << endl;
    return false;
}


