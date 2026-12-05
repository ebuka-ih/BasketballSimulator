//
// Created by william on 12/3/2026.
//

#ifndef BASKETBALLENGINE_SEASON_H
#define BASKETBALLENGINE_SEASON_H
#include <vector>

#include "../utils/PersistentObject.h"


class Game;
class Player;
class Team;

class Season : public PersistentObject {

public:
    enum class SeasonStatus {
        Scheduled,
        Preseason,
        RegularSeason,
        Playoffs,
        Completed
    };
private:
    int startYear;
    int endYear;
    SeasonStatus status;

    Team* champion = nullptr;
    Player* MVP = nullptr;
    std::vector<Team*> teams;
    std::vector<Team*> rankings;

    std::vector<Game*> games;
    public:
    explicit Season(const int id, const int start) : PersistentObject(id), startYear(start), endYear(start + 1), status(SeasonStatus::Scheduled) {
    };
    [[nodiscard]] int getStartYear() const;
    [[nodiscard]] int getEndYear() const;

    [[nodiscard]] SeasonStatus getStatus() const;

    [[nodiscard]] Team* getChampion() const;
    [[nodiscard]] Player* getMVP() const;

    const std::vector<Team*>& getTeams() const;
    const std::vector<Team*>& getRankings() const;
    [[nodiscard]] bool startSeason();

};


#endif //BASKETBALLENGINE_SEASON_H