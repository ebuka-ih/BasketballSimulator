//
// Created by william on 11/21/2026.
//

#include "Team.h"
using namespace std;

Team::Team(const string& city, const string& name) : name(name), city(city), fanbase(Fanbase(*this)), arena(*this) {
}
void Team::addPlayer(Player& player) {
        player.setTeam(this);
        players.push_back(std::make_unique<Player>(std::move(player)));
}
void Team::removePlayer(int playerId) {
    players.erase(ranges::remove_if(players, [playerId](const unique_ptr<Player>& player) {
        return player->getId() == playerId;
    }).begin());
}
