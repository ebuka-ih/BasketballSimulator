#include "PreparedStatement.h"

#include <iostream>

PreparedStatement::PreparedStatement(sqlite3 *db, const char *sql) {
    if (db != nullptr && sql != nullptr) {
        const int result = sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr);
        if (result != SQLITE_OK) {
            std::cerr << "Failed to prepare statement: " << result << std::endl;
            stmt = nullptr;
        }
    }
}
PreparedStatement::~PreparedStatement() {
    if (stmt != nullptr) {
        sqlite3_finalize(stmt);
    }
}

bool PreparedStatement::isValid() const {
    return stmt != nullptr;
}

bool PreparedStatement::bindInt(const int index, const int value) const {
    if (stmt == nullptr) {
        return false;
    }
    return sqlite3_bind_int(stmt, index, value) == SQLITE_OK;
}

bool PreparedStatement::bindDouble(const int index, const double value) const {
    if (stmt == nullptr) {
        return false;
    }
    return sqlite3_bind_double(stmt, index, value) == SQLITE_OK;
}
bool PreparedStatement::bindText(const int index, const std::string& value) const {
    if (stmt == nullptr) {
        return false;
    }
    return sqlite3_bind_text(stmt, index, value.c_str(), -1, SQLITE_TRANSIENT) == SQLITE_OK;
}
bool PreparedStatement::execute() const {
    if (stmt == nullptr) {
        return false;
    }
    const int result = sqlite3_step(stmt);
    reset();

    return result == SQLITE_DONE;
}
bool PreparedStatement::reset() const {
    if (stmt == nullptr) {
        return false;
    }
    const int resetResult = sqlite3_reset(stmt);
    const int clearBindingResult = sqlite3_clear_bindings(stmt);
    return resetResult == SQLITE_OK && clearBindingResult == SQLITE_OK;
}
int PreparedStatement::step() const {
    if (stmt == nullptr) {
        return SQLITE_MISUSE;
    }
    return sqlite3_step(stmt);
}
int PreparedStatement::getInt(const int column) const {
    if (stmt == nullptr) {
        return 0;
    }
    return sqlite3_column_int(stmt, column);
}
double PreparedStatement::getDouble(const int column) const {
    if (stmt == nullptr) {
        return 0.0;
    }
    return sqlite3_column_double(stmt, column);
}
std::string PreparedStatement::getText(const int column) const {
    if (stmt == nullptr) {
        return {};
    }
    const unsigned char* text = sqlite3_column_text(stmt, column);
    if (text == nullptr) {
        return {};
    }
    return reinterpret_cast<const char*>(text);
}





