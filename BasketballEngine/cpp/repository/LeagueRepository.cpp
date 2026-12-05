//
// Created by william on 12/3/2026.
//

#include "LeagueRepository.h"

#include "../sql/PreparedStatement.h"

LeagueRepository::LeagueRepository(DatabaseManager &manager) : manager(manager) {

}

bool LeagueRepository::save(const League &league) const {
    const PreparedStatement statement(manager.getDatabase(), LEAGUE_SQL);

    if (!statement.isValid()) {
        return false;
    }
    if (!statement.bindText(1, league.getName())) {
        return false;
        }
    return statement.execute();
}


