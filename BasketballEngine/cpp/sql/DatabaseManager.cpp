//
// Created by william on 11/30/2026.
//

#include "DatabaseManager.h"

#include <iostream>

#include "../utils/DatabaseHelper.h"
using namespace std;
bool DatabaseManager::initialize() {
    if (db != nullptr) {
        return true;
    }

    std::cout << "ATTEMPTING TO CREATE DB" << std::endl;

    const int result = sqlite3_open("basketball.db", &db);

    if (result != SQLITE_OK) {
        std::cerr << "Failed to open database: "
                  << (db ? sqlite3_errmsg(db) : sqlite3_errstr(result))
                  << '\n';

        if (db != nullptr) {
            sqlite3_close(db);
            db = nullptr;
        }

        return false;
    }

    std::cout << "DATABASE PATH: "
              << sqlite3_db_filename(db, "main")
              << std::endl;

    // Wait up to 5 seconds if another connection is busy.
    if (sqlite3_busy_timeout(db, 5000) != SQLITE_OK) {
        std::cerr << "Failed to set busy timeout.\n";

        sqlite3_close(db);
        db = nullptr;
        return false;
    }

    // Enable WAL mode.
    char* errorMessage = nullptr;

    const int walResult = sqlite3_exec(
        db,
        "PRAGMA journal_mode=WAL;",
        nullptr,
        nullptr,
        &errorMessage
    );

    if (walResult != SQLITE_OK) {
        std::cerr << "Failed to enable WAL: "
                  << (errorMessage ? errorMessage : sqlite3_errmsg(db))
                  << '\n';

        sqlite3_free(errorMessage);
        sqlite3_close(db);
        db = nullptr;

        return false;
    }

    sqlite3_free(errorMessage);

    // Enable foreign key enforcement for this connection.
    const int foreignKeyResult = sqlite3_exec(
        db,
        "PRAGMA foreign_keys = ON;",
        nullptr,
        nullptr,
        &errorMessage
    );

    if (foreignKeyResult != SQLITE_OK) {
        std::cerr << "Failed to enable foreign keys: "
                  << (errorMessage ? errorMessage : sqlite3_errmsg(db))
                  << '\n';

        sqlite3_free(errorMessage);
        sqlite3_close(db);
        db = nullptr;

        return false;
    }

    sqlite3_free(errorMessage);

    if (!createTables()) {
        std::cerr << "FAILED TO CREATE TABLES"
          << (errorMessage ? errorMessage : sqlite3_errmsg(db))
          << '\n';

        sqlite3_free(errorMessage);
        sqlite3_close(db);
        db = nullptr;
        return false;
    }
    return true;
}

bool DatabaseManager::createTables() const {
    if (db == nullptr) {
        return false;
    }
    if (!DatabaseHelper::createTable(db, "shots",
            {{"id", "INTEGER PRIMARY KEY AUTOINCREMENT"},
            {"distance", "REAL NOT NULL"},
            {"shooting", "INTEGER NOT NULL"},
            {"consistency", "INTEGER NOT NULL"},
            {"velocity", "REAL NOT NULL"},
            {"angle", "REAL NOT NULL"},
            {"height", "REAL NOT NULL"},
            {"hoop_height", "REAL NOT NULL"},
            {"slope", "REAL NOT NULL"},
            {"made", "INTEGER NOT NULL"}})) {
        return false;
            }

    if (!DatabaseHelper::createTable(db, "players",
        {{"id", "INTEGER PRIMARY KEY"}
                 , {"position", "TEXT NOT NULL"}})) {
        return false;
                 }

    if (!DatabaseHelper::createTable(db, "player_development",
{
    {"player_id", "INTEGER PRIMARY KEY"},
    {"experience", "INTEGER NOT NULL DEFAULT 0"},
    {"development_points", "INTEGER NOT NULL DEFAULT 0"},
    {"potential", "INTEGER NOT NULL DEFAULT 50"},
    {"development_rate", "REAL NOT NULL DEFAULT 1.0"},
    {"age", "INTEGER NOT NULL"},
    {"last_development_date", "TEXT"}
},
{
    "FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE"})) {
        return false;

    }
    if (!DatabaseHelper::createTable(db, "player_attributes",
    {{"player_id", "INTEGER PRIMARY KEY"}
             , {"finishing", "INTEGER NOT NULL"}
             , {"mid_range", "INTEGER NOT NULL"}
             , {"three_point", "INTEGER NOT NULL"}
             , {"four_point", "INTEGER NOT NULL"}
             , {"ball_handling", "INTEGER NOT NULL"}
             , {"passing", "INTEGER NOT NULL"}
             , {"physical_defense", "INTEGER NOT NULL"}
             , {"perimeter_defense", "INTEGER NOT NULL"}
             , {"stealing", "INTEGER NOT NULL"}
             , {"blocking", "INTEGER NOT NULL"}
             , {"rebounding", "INTEGER NOT NULL"}
             , {"speed", "INTEGER NOT NULL"}
             , {"stamina", "INTEGER NOT NULL"}
             , {"clutch", "INTEGER NOT NULL"}
             , {"consistency", "INTEGER NOT NULL"}
             , {"confidence", "INTEGER NOT NULL"}
        },
        {
            "FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE"})) {
        return false;
            }

    if (!DatabaseHelper::createTable(db, "teams",
    {{"id", "INTEGER PRIMARY KEY AUTOINCREMENT"}
         , {"name", "TEXT NOT NULL"}
         , {"abbreviation", "TEXT NOT NULL"}
         , {"city", "TEXT NOT NULL"}
         , {"budget", "INTEGER NOT NULL"}
         , {"money", "TEXT NOT NULL DEFAULT 'active'"}
         , {"fans", "TIMESTAMP NOT NULL"}})) {
        return false;
         }

    if (!DatabaseHelper::createTable(db, "team_roster",
{{"id", "INTEGER PRIMARY KEY AUTOINCREMENT"}
         , {"team_id", "INTEGER NOT NULL"}
         , {"season_id", "INTEGER NOT NULL"}
         , {"player_id", "INTEGER NOT NULL"}
         , {"jersey_number", "INTEGER NOT NULL"}
         , {"roster_status", "TEXT NOT NULL DEFAULT 'active'"}
         , {"date_joined", "TEXT NOT NULL"}
         , {"date_left", "TEXT"}
    },
    {
        "FOREIGN KEY (team_id) REFERENCES teams(id) ON DELETE CASCADE",
        "FOREIGN KEY (season_id) REFERENCES seasons(id) ON DELETE CASCADE",
        "FOREIGN KEY (player_id) REFERENCES players(id) ON DELETE CASCADE",
        "UNIQUE (team_id, season_id, player_id)"})) {
        return false;

        }

    if (!DatabaseHelper::createTable(db, "team_stats",
{{"team_id", "INTEGER NOT NULL"}
         , {"season_id", "INTEGER NOT NULL"}
         , {"games_played", "INTEGER NOT NULL"}
         , {"wins", "INTEGER NOT NULL"}
         , {"losses", "INTEGER NOT NULL"}
         , {"points", "INTEGER NOT NULL"}
         , {"blocks", "INTEGER NOT NULL"}
         , {"steals", "INTEGER NOT NULL"}
         , {"turnovers", "INTEGER NOT NULL"}
         , {"offensive_rebounds", "INTEGER NOT NULL"}
         , {"defensive_rebounds", "INTEGER NOT NULL"}
         , {"assists", "INTEGER NOT NULL"}
         , {"fg_attempt", "INTEGER NOT NULL"}
         , {"fg_made", "INTEGER NOT NULL"}
         , {"three_attempt", "INTEGER NOT NULL"}
         , {"three_made", "INTEGER NOT NULL"}
         , {"four_attempt", "INTEGER NOT NULL"}
         , {"four_made", "INTEGER NOT NULL"}

         , {"playoff_games_played", "INTEGER NOT NULL"}
         , {"playoff_wins", "INTEGER NOT NULL"}
         , {"playoff_losses", "INTEGER NOT NULL"}
         , {"playoff_points", "INTEGER NOT NULL"}
         , {"playoff_blocks", "INTEGER NOT NULL"}
         , {"playoff_steals", "INTEGER NOT NULL"}
         , {"playoff_turnovers", "INTEGER NOT NULL"}
         , {"playoff_offensive_rebounds", "INTEGER NOT NULL"}
         , {"playoff_defensive_rebounds", "INTEGER NOT NULL"}
         , {"playoff_assists", "INTEGER NOT NULL"}
         , {"playoff_fg_attempt", "INTEGER NOT NULL"}
         , {"playoff_fg_made", "INTEGER NOT NULL"}
         , {"playoff_three_attempt", "INTEGER NOT NULL"}
         , {"playoff_three_made", "INTEGER NOT NULL"}
         , {"playoff_four_attempt", "INTEGER NOT NULL"}
         , {"playoff_four_made", "INTEGER NOT NULL"}
    },
    {
        "FOREIGN KEY (team_id) REFERENCES teams(id) ON DELETE CASCADE",
        "FOREIGN KEY (season_id) REFERENCES seasons(id) ON DELETE CASCADE",
        "PRIMARY KEY (team_id, season_id)"})) {
        return false;

        }

    if (!DatabaseHelper::createTable(db, "seasons",
{{"id", "INTEGER PRIMARY KEY AUTOINCREMENT"}
         , {"start_year", "INTEGER NOT NULL"}
         , {"end_year", "INTEGER NOT NULL"}
         , {"status", "TEXT NOT NULL DEFAULT 'active'"}
         , {"champion", "INTEGER NOT NULL"}
         , {"mvp", "INTEGER NOT NULL"}
    },
    {
        "FOREIGN KEY (champion) REFERENCES teams(id)",
        "FOREIGN KEY (mvp) REFERENCES players(id)"})) {
        return false;

        }
    if (!DatabaseHelper::createTable(db, "leagues",
{{"id", "INTEGER PRIMARY KEY AUTOINCREMENT"}
     , {"name", "INTEGER NOT NULL"}
     , {"created_at", "TEXT NOT NULL DEFAULT CURRENT_TIMESTAMP"}})) {
        return false;
}
    if (!DatabaseHelper::createTable(db, "league_teams", {
    {"league_id", "INTEGER NOT NULL"},
    {"team_id", "INTEGER NOT NULL"},
    {"PRIMARY KEY (league_id, team_id)", ""},
    {"FOREIGN KEY (league_id)", "REFERENCES leagues(id) ON DELETE CASCADE"},
    {"FOREIGN KEY (team_id)", "REFERENCES teams(id) ON DELETE CASCADE"}})) {
        return false;
    }
    cout << "ALL TABLES CREATED" << endl;
    return true;
}
sqlite3_stmt *DatabaseManager::prepareStatement(const char* sql) const {
    if (db == nullptr || sql == nullptr) {
        return nullptr;
    }

    sqlite3_stmt* stmt = nullptr;
    if (const int result = sqlite3_prepare_v2(db, sql,-1, &stmt,nullptr); result != SQLITE_OK) {
        std::cerr << "Failed to prepare statement: " << sqlite3_errmsg(db) << '\n';
        return nullptr;
    }
    return stmt;
}

bool DatabaseManager::execute(const char *sql) const {
    if (db == nullptr || sql == nullptr) {
        std::cerr << "Invalid database connection or SQL statement.\n";
        return false;
    }
    char* errorMessage = nullptr;
    if (const int result = sqlite3_exec(db, sql,nullptr, nullptr, &errorMessage); result != SQLITE_OK) {
        std::cerr << "Failed to execute statement: " << sqlite3_errmsg(db) << '\n';
        sqlite3_free(errorMessage);
        return false;
    }
    sqlite3_free(errorMessage);
    return true;
}
int DatabaseManager::getHighestSeasonYear() const {
    sqlite3_stmt* stmt = prepareStatement(
        "SELECT COALESCE(MAX(start_year), 1999) + 1 FROM seasons;"
    );

    if (stmt == nullptr) {
        return 0;
    }

    int year = 0;

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        year = sqlite3_column_int(stmt, 0);
    }

    sqlite3_finalize(stmt);

    return year;
}
bool DatabaseManager::dropTables() {
    return false;
}
void DatabaseManager::close() {
    if (db == nullptr) {
        return;
    }
    if (const bool result = sqlite3_close(db); result != SQLITE_OK) {
        std::cerr << "Failed to close database: " << sqlite3_errmsg(db) << '\n';
        return;
    }
    db = nullptr;
}
bool DatabaseManager::beginTransaction() const {
    return execute("BEGIN TRANSACTION;");
}

bool DatabaseManager::commitTransaction() const {
    return execute("COMMIT;");
}

bool DatabaseManager::rollbackTransaction() const {
    return execute("ROLLBACK;");
}

