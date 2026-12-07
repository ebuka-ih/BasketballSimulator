//
// Created by william on 12/3/2026.
//

#ifndef BASKETBALLENGINE_LEAGUE_H
#define BASKETBALLENGINE_LEAGUE_H
#include <memory>
#include <string>
#include <vector>

#include "../utils/PersistentObject.h"
#include "../season/Season.h"

class League : public PersistentObject {
    std::string name;
    std::vector<int> teams;
    std::vector<std::unique_ptr<Season>> seasons;

public:
    explicit League(const std::string& name) : name(name) {};
    League(const int id, const std::string& name) : PersistentObject(id), name(name) {};

    [[nodiscard]] const std::string& getName() const {  return name; }
    [[nodiscard]] const std::vector<int>& getTeams() const { return teams; }
    [[nodiscard]] const std::vector<std::unique_ptr<Season>>& getSeasons() const { return seasons; }
    [[nodiscard]] const Season* getSeason(int seasonId) const;
    [[nodiscard]] const Season* getCurrentSeason() const;

    [[nodiscard]] bool startCurrentSeason() const;

    [[nodiscard]] Season* createSeason();
    [[nodiscard]] bool addTeam(int teamId);
    [[nodiscard]] bool removeTeam(int teamId);
    [[nodiscard]] bool hasTeam(int teamId) const;
    ~League();
};


#endif //BASKETBALLENGINE_LEAGUE_H