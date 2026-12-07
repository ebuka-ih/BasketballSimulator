//
// Created by william on 12/3/2026.
//

#include "TeamRepository.h"

#include <iostream>
#include <ostream>

#include "../sql/PreparedStatement.h"

bool TeamRepository::save(Team& team) const {
    return saveTeam(team);
}

bool TeamRepository::save(Team& team, const int seasonId) const {
    if (!manager.beginTransaction()) {
        return false;
    }
    if (!saveTeam(team) || !saveRoster(team, seasonId) || !saveStats(team, seasonId)) {
        if (!manager.rollbackTransaction()) {

        }
        return false;
    }
    return manager.commitTransaction();
}
bool TeamRepository::saveTeam(Team& team) const {
    const PreparedStatement statement(manager.getDatabase(), TEAM_SQL);

    if (!statement.isValid()) {
        return false;
    }
    if (!statement.bindText(1, team.getName()) ||
        !statement.bindText(2, team.abbreviationTemp) ||
        !statement.bindText(3, team.getCity()) ||
        !statement.bindInt(4, team.budgetTemp) ||
        !statement.bindInt(5, team.moneyTemp) ||
        !statement.bindInt(6, team.fansTemp)) {
        return false;
        }
    if (!statement.execute()) {
        return false;
    }
    const int id = static_cast<int>(sqlite3_last_insert_rowid(manager.getDatabase()));
    team.setId(id);
    return true;
}
bool TeamRepository::saveRoster(const Team& team, const int seasonId) const {
    const PreparedStatement statement(manager.getDatabase(), TEAM_ROSTER_SQL);

    if (!statement.isValid()) {
        return false;
    }
    for (const auto& player : team.getPlayers()) {
        if (!statement.bindInt(1, team.getId()) ||
            !statement.bindInt(2, seasonId) ||
            !statement.bindInt(3, player->getId()) ||
            !statement.bindInt(4, 30) || // JERSEY NUM
            !statement.bindText(5, "ACTIVE") || // ROSTER STATUS
            !statement.bindText(6, "12-3-2027") || // DATE JOINED
            !statement.bindText(7, "null")) { // DATE LEFT
            return false;
            }
        if (!statement.execute()) {
            return false;
        }

        if (!statement.reset()) {
            return false;
        }
    }
    return true;
}
bool TeamRepository::saveStats(const Team& team, const int seasonId) const {
    const PreparedStatement statement(manager.getDatabase(), TEAM_STATS_SQL);

    if (!statement.isValid()) {
        return false;
    }
    if (!statement.bindInt(1, team.getId()) ||
        !statement.bindInt(2, seasonId) ||
        !statement.bindInt(3, 84) ||
        !statement.bindInt(4, 76) ||
        !statement.bindInt(5, 8) ||
        !statement.bindInt(6, 76) ||
        !statement.bindInt(7, 76) ||
        !statement.bindInt(8, 76) ||
        !statement.bindInt(9, 76) ||
        !statement.bindInt(10, 76) ||
        !statement.bindInt(11, 76) ||
        !statement.bindInt(12, 76) ||
        !statement.bindInt(13, 76) ||
        !statement.bindInt(14, 76) ||
        !statement.bindInt(15, 76) ||
        !statement.bindInt(16, 76) ||
        !statement.bindInt(17, 76) ||
        !statement.bindInt(18, 76) ||
        !statement.bindInt(19, 76) ||
        !statement.bindInt(20, 76) ||
        !statement.bindInt(21, 76) ||
        !statement.bindInt(22, 76) ||
        !statement.bindInt(23, 76) ||
        !statement.bindInt(24, 76) ||
        !statement.bindInt(25, 76) ||
        !statement.bindInt(26, 76) ||
        !statement.bindInt(27, 76) ||
        !statement.bindInt(28, 76) ||
        !statement.bindInt(29, 76) ||
        !statement.bindInt(30, 76) ||
        !statement.bindInt(31, 76) ||
        !statement.bindInt(32, 76) ||
        !statement.bindInt(33, 76) ||
        !statement.bindInt(34, 76)) {
        return false;
        }
    return statement.execute();
}