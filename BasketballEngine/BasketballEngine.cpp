#include "BasketballEngine.h"

#include <iostream>
#include <ostream>

#include "cpp/league/League.h"
#include "cpp/repository/TeamRepository.h"

bool BasketballEngine::initialize() {
    if (!manager.initialize()) {
        return false;
    }
    return true;
}

bool BasketballEngine::createLeague(const string& name, const int teams) {
    auto league = std::make_unique<League>(name);
    if (!leagueRepository.insertLeague(*league)) {
        return false;
    }
    cout << "CHECK UNO " << endl;
    activeLeague = std::move(league);
    cout << "LEAGUE " << activeLeague->getName() << " SUCCESSFULLY CREATED" << endl;
    NameGenerator nameGenerator;
    for (int i = 0; i < teams; i++) {
        Team team(nameGenerator.generateCityName(), nameGenerator.generateTeamName());
        if (!teamRepository.save(team)) {
            return false;
        }
        cout << team.getId() << " TEAM ID" << endl;
        (void) activeLeague->addTeam(team.getId());
    }
    if (!leagueRepository.save(*activeLeague)) {
        return false;
    }
    return true;
}


