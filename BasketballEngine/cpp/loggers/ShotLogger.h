//
// Created by william on 11/27/2026.
//

#ifndef BASKETBALLENGINE_SHOTLOGGER_H
#define BASKETBALLENGINE_SHOTLOGGER_H
#include "../../external_libs/sqlite3.h"
class Player;
struct ShotContext;
struct ShotTrajectory;

class ShotLogger {

    sqlite3* db = nullptr;
    sqlite3_stmt* insertStmt = nullptr;
    int pendingShots = 0;
    static constexpr int BATCH_SIZE = 1000;
public:
    bool initialize();
    bool logShot(const Player& player, const ShotContext& context, const ShotTrajectory& trajectory, bool made);
    bool flush();
    void close();
    ~ShotLogger();
};


#endif //BASKETBALLENGINE_SHOTLOGGER_H