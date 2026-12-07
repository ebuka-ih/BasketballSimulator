//
// Created by william on 11/21/2026.
//

#ifndef BASKETBALLENGINE_PLAYER_H
#define BASKETBALLENGINE_PLAYER_H
#include <optional>
#include <string>

#include "PlayAssignment.h"
#include "Attributes.h"
#include "../utils/PersistentObject.h"
class OffensivePlay;
class Team;
using namespace std;

class Player : public PersistentObject{
public:
    enum class Position {
        PG,
        SG,
        SF,
        PF,
        C
    };
private:
    int leagueId;
    Position position;
    optional<Coordinate> coordinate;
    int experience = 0;
    int potential = 0;
    int talent = 0;

    int age = 0;
    int health = 0;
    OffensivePlay* currentPlay = nullptr;
    optional<PlayAssignment*> assignment = nullptr;
    Team* team = nullptr;
    bool onCourt = true;

    // Route route
    // PathType movementGoal
    // Contract contract
    // Personality personality
    Attributes stats;
public:
    explicit Player(const Position position, const Attributes& attributes, const int leagueId) : leagueId(leagueId), position(position), stats(attributes) {
    }
    Player(const int id, const Position position, const Attributes& stat, const int leagueId) : PersistentObject(id), leagueId(leagueId), position(position), stats(stat) {
    }
    [[nodiscard]] const optional<Coordinate>& getCoordinate() const { return coordinate; }
    [[nodiscard]] OffensivePlay* getCurrentPlay() const;
    [[nodiscard]] PlayAssignment* getPlayAssignment() const;
    [[nodiscard]] Team* getTeam() const { return team; }
    [[nodiscard]] Attributes getAttributes() const { return stats; }
    [[nodiscard]] Attributes& getAttributes() { return stats; }
    void setCoordinate(const Coordinate& pos) { this->coordinate = pos; }
    [[nodiscard]] Position getPosition() const {  return position; }
    [[nodiscard]] string getPositionName() const;
    [[nodiscard]] bool isOnCourt() const { return onCourt; }
    void setTeam(Team* t) { this->team = t; }
};


#endif //BASKETBALLENGINE_PLAYER_H