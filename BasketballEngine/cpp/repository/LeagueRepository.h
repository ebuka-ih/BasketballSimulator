//
// Created by william on 12/3/2026.
//

#ifndef BASKETBALLENGINE_LEAGUEREPOSITORY_H
#define BASKETBALLENGINE_LEAGUEREPOSITORY_H


#include "../sql/DatabaseManager.h"
#include "../league/League.h"

class LeagueRepository {
    DatabaseManager& manager;
    static constexpr auto LEAGUE_SQL =  R"(INSERT INTO leagues (name) VALUES (?))";
    public:
    bool save(const League& league) const;
    explicit LeagueRepository(DatabaseManager& manager);
};


#endif //BASKETBALLENGINE_LEAGUEREPOSITORY_H