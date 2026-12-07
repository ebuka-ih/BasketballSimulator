//
// Created by william on 11/24/2026.
//

#ifndef BASKETBALLENGINE_BASKETBALLENGINE_H
#define BASKETBALLENGINE_BASKETBALLENGINE_H
#include "cpp/game/GameRunner.h"
#include "cpp/repository/LeagueRepository.h"
#include "cpp/loggers/ShotLogger.h"
#include "cpp/repository/PlayerRepository.h"
#include "cpp/registrar/GameRegistry.h"
#include "cpp/repository/TeamRepository.h"
#include "cpp/utils/NameGenerator.h"

class BasketballEngine {
    DatabaseManager manager;
    GameRegistry gameRegistry;
    ShotLogger shotLogger;
    PlayerRepository playerRepository;
    TeamRepository teamRepository;
    GameRunner gameRunner;
    LeagueRepository leagueRepository;
    std::unique_ptr<League> activeLeague = nullptr;

public:
    BasketballEngine() : playerRepository(manager), teamRepository(manager), gameRunner(gameRegistry), leagueRepository(manager) {
    }

    bool initialize();
    DatabaseManager& getDatabaseManager() {
        return manager;
    }
    GameRegistry& getGameRegistry() {
        return gameRegistry;
    }
    ShotLogger& getShotLogger() {
        return shotLogger;
    }
    PlayerRepository& getPlayerRepository() {
        return playerRepository;
    }
    TeamRepository& getTeamRepository() {
        return teamRepository;
    }
    GameRunner& getGameRunner() {
        return gameRunner;
    }
    LeagueRepository& getLeagueRepository() {
        return leagueRepository;
    }
    unique_ptr<League> getActiveLeague();
    bool setActiveLeague(int leagueId);
    bool createSeason() const;
    bool createLeague(const string &name, int teams);
};


#endif //BASKETBALLENGINE_BASKETBALLENGINE_H