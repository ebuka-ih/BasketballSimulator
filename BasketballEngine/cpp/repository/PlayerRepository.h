//
// Created by william on 11/30/2026.
//

#ifndef BASKETBALLENGINE_PLAYERREPOSITORY_H
#define BASKETBALLENGINE_PLAYERREPOSITORY_H
#include <memory>
#include <unordered_map>

#include "../player/Player.h"
#include "../sql/DatabaseManager.h"


class PlayerRepository {
    DatabaseManager& manager;
    static constexpr auto PLAYER_SQL = R"(INSERT INTO players (id, position, league_id) VALUES (?, ?, ?) ON CONFLICT(id) DO UPDATE SET position = excluded.position)";
    unordered_map<int, unique_ptr<Player>> cache;

    public:
    explicit PlayerRepository(DatabaseManager& manager);
    bool savePlayer(const Player& player) const;
    bool savePlayers(const std::vector<Player>& player) const;
    Player* getPlayer(int id);

    void unloadPlayer(int id);

    void clearCache();
};


#endif //BASKETBALLENGINE_PLAYERREPOSITORY_H