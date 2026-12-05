//
// Created by william on 12/1/2026.
//

#ifndef BASKETBALLENGINE_DATABASEHELPER_H
#define BASKETBALLENGINE_DATABASEHELPER_H
#include <string>
#include <vector>
#include "../../external_libs/sqlite3.h"

class DatabaseHelper {
struct ColumnDefinition {
    std::string name;
    std::string definition;
};
public:
    static bool createTable(sqlite3 *db, const std::string &tableName, const std::vector<ColumnDefinition>& columns, const std::vector<std::string>& constraints = {});
};
#endif //BASKETBALLENGINE_DATABASEHELPER_H