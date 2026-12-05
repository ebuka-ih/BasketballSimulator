//
// Created by william on 12/2/2026.
//

#ifndef BASKETBALLENGINE_PREPAREDSTATEMENT_H
#define BASKETBALLENGINE_PREPAREDSTATEMENT_H
#include <string>

#include "../../external_libs/sqlite3.h"

class PreparedStatement {
    sqlite3_stmt* stmt = nullptr;
public:
    PreparedStatement(sqlite3* db, const char* sql);
    ~PreparedStatement();
    PreparedStatement(const PreparedStatement&) = delete;
    PreparedStatement& operator=(const PreparedStatement&) = delete;

    bool isValid() const;
    bool bindInt(int index, int value) const;
    bool bindDouble(int index, double value) const;
    bool bindText(int index, const std::string& value) const;

    bool execute() const;
    bool reset() const;

    int step() const;
    int getInt(int column) const;
    double getDouble(int column) const;
    std::string getText(int column) const;
};
#endif //BASKETBALLENGINE_PREPAREDSTATEMENT_H