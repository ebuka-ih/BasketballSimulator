//
// Created by william on 11/30/2026.
//

#ifndef BASKETBALLENGINE_DATABASEMANAGER_H
#define BASKETBALLENGINE_DATABASEMANAGER_H
#include "../../external_libs/sqlite3.h"

class DatabaseManager {
    sqlite3* db = nullptr;
    sqlite3_stmt* savePlayerStatement = nullptr;

    [[nodiscard]] bool createTables() const;
    [[nodiscard]] bool dropTables();
    public:
    [[nodiscard]] bool initialize();
    [[nodiscard]] bool execute(const char* sql) const;
    [[nodiscard]] sqlite3_stmt* prepareStatement(const char* sql) const;
    [[nodiscard]] sqlite3* getDatabase() const { return db; }
    [[nodiscard]] int getHighestSeasonYear() const;

    bool beginTransaction() const;
    bool commitTransaction() const;
    bool rollbackTransaction() const;
    void close();
};


#endif //BASKETBALLENGINE_DATABASEMANAGER_H