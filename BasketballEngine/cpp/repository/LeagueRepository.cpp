//
// Created by william on 12/3/2026.
//

#include "LeagueRepository.h"

#include <iostream>
#include <ostream>

#include "../sql/PreparedStatement.h"

LeagueRepository::LeagueRepository(DatabaseManager &manager) : manager(manager) {

}
bool LeagueRepository::insertLeague(League &league) const {
    const PreparedStatement statement(manager.getDatabase(), LEAGUE_SQL);
    if (!statement.isValid()) {
        return false;
    }
    if (!statement.bindText(1, league.getName())) {
        return false;
    }
    const bool result = statement.execute();
    if (!result) {
        return false;
    }
    const int id = static_cast<int>(sqlite3_last_insert_rowid(manager.getDatabase()));
    league.setId(id);
    return true;
}

bool LeagueRepository::save(const League &league) const {
    const PreparedStatement statement(manager.getDatabase(), LEAGUE_TEAMS_SQL);
    const int leagueId = league.getId();
    if (!statement.isValid()) {
        return false;
    }
    for (const int team : league.getTeams()) {
        std::cout << "SAVING LEAGUE TEAM ID: " << team << std::endl; // work here not saving
        std::cout << leagueId << ":" << team << std::endl;
        if (!statement.bindInt(1, leagueId) || !statement.bindInt(2, team)) {
            return false;
        }
        if (!statement.execute()) {
            return false;
        }
    }
    return true;
}


