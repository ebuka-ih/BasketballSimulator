#include <iostream>
#include "ShotLogger.h"

#include "../game/mechanics/shooting/ShotContext.h"
#include "../game/mechanics/shooting/ShotTrajectory.h"
#include "../player/Player.h"

bool ShotLogger::initialize() {
    cout << "ATTEMPTING TO CREATE DB" << endl;
    if (sqlite3_open("shots.db", &db) != SQLITE_OK) {
        std::cerr << "Failed to open database: "
                  << sqlite3_errmsg(db) << '\n';

        sqlite3_close(db);
        db = nullptr;
        return false;
    }
    cout << "DATABASE PATH: "
         << sqlite3_db_filename(db, "main")
         << endl;
    // Wait up to 5 seconds if another connection holds a lock.
    sqlite3_busy_timeout(db, 5000);

    // Allow readers while writing.
    char* errorMessage = nullptr;

    if (sqlite3_exec(
        db,
        "PRAGMA journal_mode=WAL;",
        nullptr,
        nullptr,
        &errorMessage
    ) != SQLITE_OK) {
        std::cerr << "Failed to enable WAL: "
                  << (errorMessage ? errorMessage : sqlite3_errmsg(db))
                  << '\n';

        sqlite3_free(errorMessage);
        close();
        return false;
    }

    const auto sql = R"(
        CREATE TABLE IF NOT EXISTS shots (
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            distance REAL NOT NULL,
            shooting INTEGER NOT NULL,
            consistency INTEGER NOT NULL,
            velocity REAL NOT NULL,
            angle REAL NOT NULL,
            height REAL NOT NULL,
            hoop_height REAL NOT NULL,
            slope REAL NOT NULL,
            made INTEGER NOT NULL,
            created_at DATETIME DEFAULT CURRENT_TIMESTAMP
        );
    )";

    if (sqlite3_exec(
        db, sql, nullptr, nullptr, &errorMessage
    ) != SQLITE_OK) {
        std::cerr << "SQLite initialization failed: "
                  << (errorMessage ? errorMessage : sqlite3_errmsg(db))
                  << '\n';

        sqlite3_free(errorMessage);
        close();
        return false;
    }

    const char* prep = R"(
        INSERT INTO shots (
            distance, shooting, consistency,
            velocity, angle, height,
            hoop_height, slope, made
        )
        VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?);
    )";

    if (sqlite3_prepare_v2(
        db,
        prep,
        -1,
        &insertStmt,
        nullptr
    ) != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: "
                  << sqlite3_errmsg(db) << '\n';

        close();
        return false;
    }

    if (sqlite3_exec(
        db,
        "BEGIN TRANSACTION;",
        nullptr,
        nullptr,
        nullptr
    ) != SQLITE_OK) {
        std::cerr << "Failed to begin transaction: "
                  << sqlite3_errmsg(db) << '\n';

        close();
        return false;
    }
    cout << "DB SUCCESSFULLY CREATED" << endl;
    return true;
}
bool ShotLogger::logShot(const Player& player, const ShotContext& context, const ShotTrajectory& trajectory, const bool made) {
    const double distance = context.getDistance();
    sqlite3_bind_double(insertStmt, 1, distance);
    sqlite3_bind_int(insertStmt, 2, player.getAttributes().getShootingStat(context.getShotZone()));
    sqlite3_bind_int(insertStmt, 3, player.getAttributes().getConsistency());
    sqlite3_bind_double(insertStmt, 4, trajectory.initialVelocity);
    sqlite3_bind_double(insertStmt, 5, trajectory.launchAngle);
    sqlite3_bind_double(insertStmt, 6, trajectory.getHeight(distance));
    sqlite3_bind_double(insertStmt, 7, 10.0);
    sqlite3_bind_double(insertStmt, 8, trajectory.getSlope(distance));
    sqlite3_bind_double(insertStmt, 9, made ? 1 : 0);

    const int result = sqlite3_step(insertStmt);

    sqlite3_reset(insertStmt);
    sqlite3_clear_bindings(insertStmt);

    if (result != SQLITE_DONE) {
        std::cerr << "Failed to insert shot: "
                  << sqlite3_errmsg(db) << '\n';
        return false;
    }

    pendingShots++;

    if (pendingShots >= BATCH_SIZE) {
        cout << "ADDING DATA (" << pendingShots << ")" << endl;
        return flush();
    }

    return true;
}
bool ShotLogger::flush() {
    if (pendingShots == 0)
        return true;

    if (sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr)
        != SQLITE_OK) {
        std::cerr << "Failed to commit shots: "
                  << sqlite3_errmsg(db) << '\n';
        return false;
        }

    pendingShots = 0;

    if (sqlite3_exec(db, "BEGIN TRANSACTION;", nullptr, nullptr, nullptr)
        != SQLITE_OK) {
        return false;
        }
    cout << "SUCCESSFULLY FLUSHED DATA" << endl;
    return true;
}
void ShotLogger::close() {
    if (!db) return;

    if (pendingShots > 0) {
        sqlite3_exec(db, "COMMIT;", nullptr, nullptr, nullptr);
    } else {
        sqlite3_exec(db, "ROLLBACK;", nullptr, nullptr, nullptr);
    }

    sqlite3_finalize(insertStmt);
    insertStmt = nullptr;

    sqlite3_close(db);
    db = nullptr;

    pendingShots = 0;
}

ShotLogger::~ShotLogger() {
    close();
}
