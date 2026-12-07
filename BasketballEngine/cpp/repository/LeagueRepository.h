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
    static constexpr auto LEAGUE_TEAMS_SQL =  R"(INSERT INTO league_teams (league_id, team_id) VALUES (?, ?))";
    public:
    bool insertLeague(League& league) const;
    bool save(const League& league) const;
    explicit LeagueRepository(DatabaseManager& manager);
};


#endif //BASKETBALLENGINE_LEAGUEREPOSITORY_H