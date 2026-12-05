//
// Created by william on 12/3/2026.
//

#ifndef BASKETBALLENGINE_TEAMREPOSITORY_H
#define BASKETBALLENGINE_TEAMREPOSITORY_H
#include <memory>
#include <unordered_map>

#include "../team/Team.h"
#include "../sql/DatabaseManager.h"

class TeamRepository {
    DatabaseManager& manager;
    static constexpr auto* TEAM_SQL = R"(INSERT INTO teams (name, abbreviation, city, budget, money, fans) VALUES (?, ?, ?, ?, ?, ?))";
    static constexpr auto* UPDATE_TEAM_SQL = R"(UPDATE teams SET name = ?, abbreviation = ?, city = ?, budget = ?, money = ?, fans = ? WHERE id = ?)";

    static constexpr auto* TEAM_ROSTER_SQL = R"(INSERT INTO team_roster (team_id, season_id, player_id, jersey_number, roster_status, date_joined, date_left) VALUES (?, ?, ?, ?, ?, ?, ?) ON CONFLICT(team_id, season_id, player_id) DO UPDATE SET jersey_number = excluded.jersey_number, roster_status = excluded.roster_status, date_joined = excluded.date_joined, date_left = excluded.date_left)";
    static constexpr auto* TEAM_STATS_SQL =
        R"(INSERT INTO team_stats ("
        "team_id, season_id, "
        "games_played, wins, losses, "
        "points, blocks, steals, turnovers, "
        "offensive_rebounds, defensive_rebounds, assists, "
        "fg_attempt, fg_made, "
        "three_attempt, three_made, "
        "four_attempt, four_made, "
        "playoff_games_played, playoff_wins, playoff_losses, "
        "playoff_points, playoff_blocks, playoff_steals, "
        "playoff_turnovers, playoff_offensive_rebounds, "
        "playoff_defensive_rebounds, playoff_assists, "
        "playoff_fg_attempt, playoff_fg_made, "
        "playoff_three_attempt, playoff_three_made, "
        "playoff_four_attempt, playoff_four_made"
        ") VALUES ("
        "?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, "
        "?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?"
        ");)";

    unordered_map<int, unique_ptr<Team>> cache;
    bool saveTeam(const Team& team) const;
    bool saveRoster(const Team& team, int seasonId) const;
    bool saveStats(const Team& team, int seasonId) const;

public:
    explicit TeamRepository(DatabaseManager& manager) : manager(manager) {}
    bool save(const Team& team) const;
    bool save(const Team& team, int seasonId) const;

    bool saveAll() const;
    Team* getTeam(int id);
    void unloadTeam(int id);
    void clearCache();
};


#endif //BASKETBALLENGINE_TEAMREPOSITORY_H