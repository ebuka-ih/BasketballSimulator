//
// Created by william on 11/23/2026.
//

#ifndef BASKETBALLENGINE_POSSESSIONLOG_H
#define BASKETBALLENGINE_POSSESSIONLOG_H

class Player;
enum class ShotZone;
class Possession;
class PossessionLog {
    Possession* possession;

public:
    enum class ShotOutcome {
        MADE,
        MISSED,
        BLOCKED
    };
    enum class ReboundType {
        OFFENSIVE,
        DEFENSIVE
    };
    enum class PassOutcome {
        SUCCESSFUL,
        OUT_OF_BOUNDS,
        INTERCEPTED,
        DROPPED,
        DEFLECTED,
        BLOCKED
    };
    void logPass(Possession* possession, Player* passer, Player* intendedReceiver, PassOutcome outcome, Player* defender = nullptr);
    void logShot(Possession* possession, Player* shooter, ShotZone shot, int distance, ShotOutcome outcome, Player* defender = nullptr);
    void logRebound(Possession* possession, Player* rebounder, ReboundType type);
};


#endif //BASKETBALLENGINE_POSSESSIONLOG_H