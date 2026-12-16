#include "SqliteDatabase.h"
#ifdef _WIN32
#include <winsqlite/winsqlite3.h>   // SQLite, įdiegta kartu su Windows 10/11 SDK
#else
#include <sqlite3.h>
#endif
#include <stdexcept>

namespace {
[[noreturn]] void fail(sqlite3* db, const std::string& what) {
    throw std::runtime_error(what + ": " + (db ? sqlite3_errmsg(db) : "nežinoma klaida"));
}
}  // namespace

// ===== SqliteDatabase =====

SqliteDatabase::SqliteDatabase(const std::string& path) {
    if (sqlite3_open(path.c_str(), &db_) != SQLITE_OK) {
        const std::string message = db_ ? sqlite3_errmsg(db_) : "nepavyko išskirti atminties";
        sqlite3_close(db_);
        db_ = nullptr;
        throw std::runtime_error("Nepavyko atidaryti duomenų bazės " + path + ": " + message);
    }
    execute("PRAGMA foreign_keys = ON;");
}

SqliteDatabase::~SqliteDatabase() { sqlite3_close(db_); }

void SqliteDatabase::execute(const std::string& sql) {
    char* error = nullptr;
    if (sqlite3_exec(db_, sql.c_str(), nullptr, nullptr, &error) != SQLITE_OK) {
        const std::string message = error ? error : "nežinoma klaida";
        sqlite3_free(error);
        throw std::runtime_error("SQL klaida: " + message);
    }
}

int SqliteDatabase::lastInsertId() const {
    return static_cast<int>(sqlite3_last_insert_rowid(db_));
}

// ===== SqliteStatement =====

SqliteStatement::SqliteStatement(const SqliteDatabase& db, const std::string& sql)
    : db_(db.handle()) {
    if (sqlite3_prepare_v2(db_, sql.c_str(), -1, &stmt_, nullptr) != SQLITE_OK)
        fail(db_, "Nepavyko paruošti užklausos");
}

SqliteStatement::~SqliteStatement() { sqlite3_finalize(stmt_); }

void SqliteStatement::bind(int index, int value) {
    if (sqlite3_bind_int(stmt_, index, value) != SQLITE_OK) fail(db_, "Klaida perduodant parametrą");
}

void SqliteStatement::bind(int index, double value) {
    if (sqlite3_bind_double(stmt_, index, value) != SQLITE_OK) fail(db_, "Klaida perduodant parametrą");
}

void SqliteStatement::bind(int index, const std::string& value) {
    if (sqlite3_bind_text(stmt_, index, value.c_str(), static_cast<int>(value.size()),
                          SQLITE_TRANSIENT) != SQLITE_OK)
        fail(db_, "Klaida perduodant parametrą");
}

bool SqliteStatement::step() {
    const int result = sqlite3_step(stmt_);
    if (result == SQLITE_ROW) return true;
    if (result == SQLITE_DONE) return false;
    fail(db_, "Klaida vykdant užklausą");
}

void SqliteStatement::reset() {
    sqlite3_reset(stmt_);
    sqlite3_clear_bindings(stmt_);
}

bool SqliteStatement::isNull(int column) const {
    return sqlite3_column_type(stmt_, column) == SQLITE_NULL;
}

int SqliteStatement::columnInt(int column) const { return sqlite3_column_int(stmt_, column); }

double SqliteStatement::columnDouble(int column) const {
    return sqlite3_column_double(stmt_, column);
}

std::string SqliteStatement::columnText(int column) const {
    const auto* text = sqlite3_column_text(stmt_, column);
    return text ? reinterpret_cast<const char*>(text) : "";
}

// ===== SqliteTransaction =====

SqliteTransaction::SqliteTransaction(SqliteDatabase& db) : db_(db) { db_.execute("BEGIN;"); }

SqliteTransaction::~SqliteTransaction() {
    if (done_) return;
    try {
        db_.execute("ROLLBACK;");
    } catch (...) {
        // destruktorius negali mesti išimčių
    }
}

void SqliteTransaction::commit() {
    db_.execute("COMMIT;");
    done_ = true;
}
