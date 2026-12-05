#include <string>
#include "DatabaseHelper.h"

#include <iostream>
#include <sstream>

bool DatabaseHelper::createTable(sqlite3 *db, const std::string &tableName, const std::vector<ColumnDefinition> &columns, const std::vector<std::string>& constraints) {

    if (db == nullptr || tableName.empty() || columns.empty()) {
        std::cerr << "Invalid database or table definition.\n";
        return false;
    }

    std::string sql = "CREATE TABLE IF NOT EXISTS " + tableName + " (";
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);

    for (size_t i = 0; i < columns.size(); ++i) {
        if (columns[i].name.empty() ||
            columns[i].definition.empty()) {
            std::cerr << "Invalid column definition.\n";
            return false;
            }

        sql += columns[i].name + " " + columns[i].definition;

        if (i + 1 < columns.size()) {
            sql += ", ";
        }
    }
    for (const auto& constraint : constraints) {
        if (constraint.empty()) {
            std::cerr << "Invalid table constraint.\n";
            return false;
        }
        sql += ", " + constraint;
    }
    sql += ");";
    char* errorMessage = nullptr;

    const int result = sqlite3_exec(
        db,
        sql.c_str(),
        nullptr,
        nullptr,
        &errorMessage
    );

    if (result != SQLITE_OK) {
        std::cerr << "Failed to create table "
                  << tableName << ": "
                  << (errorMessage ? errorMessage : sqlite3_errmsg(db))
                  << '\n';

        sqlite3_free(errorMessage);
        return false;
    }

    return true;
}
