//
// Created by william on 11/30/2026.
//

#include "PlayerRepository.h"

#include <iostream>

#include "../sql/PreparedStatement.h"

PlayerRepository::PlayerRepository(DatabaseManager &manager) : manager(manager){
}

bool PlayerRepository::savePlayer(const Player& player) const {
    const PreparedStatement statement(manager.getDatabase(), PLAYER_SQL);
    if (!statement.isValid()) {
        return false;
    }
    if (!statement.bindInt(1, player.getId()) ||
        !statement.bindText(2, player.getPositionName())) {
        return false;
    }
    return statement.execute();
}
bool PlayerRepository::savePlayers(const std::vector<Player>& players) const {
    if (players.empty()) {
        return true;
    }
    if (!manager.execute("BEGIN TRANSACTION;")) {
        return false;
    }
    const PreparedStatement statement(manager.getDatabase(), PLAYER_SQL);
    if (!statement.isValid()) {
        if (!manager.execute("ROLLBACK;")) {
            std::cerr << "Failed to rollback transaction.\n";
        };
        return false;
    }
    for (const Player& player : players) {
        if (!statement.bindInt(1, player.getId()) || !statement.bindText(2, player.getPositionName()) || !statement.execute()) {
            if (!manager.execute("ROLLBACK;")) {
                std::cerr << "Failed to rollback transaction.\n";
            }
            return false;
        }
    }

    if (!manager.execute("COMMIT;")) {
        if (!manager.execute("ROLLBACK;")) {
            std::cerr << "Failed to rollback transaction.\n";
        }
        return false;
    }
    return true;
}
void PlayerRepository::clearCache() {

}
Player *PlayerRepository::getPlayer(int id) {
    return nullptr;
}
void PlayerRepository::unloadPlayer(int id) {

}



