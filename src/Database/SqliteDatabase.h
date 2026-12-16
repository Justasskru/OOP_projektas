#pragma once
#include <string>

struct sqlite3;
struct sqlite3_stmt;

// Atidaryta SQLite duomenų bazė. Uždaroma automatiškai (RAII).
// Klaidos metamos kaip std::runtime_error.
class SqliteDatabase {
    sqlite3* db_ = nullptr;

public:
    explicit SqliteDatabase(const std::string& path);
    ~SqliteDatabase();
    SqliteDatabase(const SqliteDatabase&) = delete;
    SqliteDatabase& operator=(const SqliteDatabase&) = delete;

    void execute(const std::string& sql);   // SQL be rezultatų (CREATE, BEGIN, ...)
    int lastInsertId() const;               // paskutinio INSERT eilutės ID
    sqlite3* handle() const { return db_; }
};

// Paruošta SQL užklausa su parametrais (?), apsaugo nuo SQL injekcijų.
class SqliteStatement {
    sqlite3* db_;
    sqlite3_stmt* stmt_ = nullptr;

public:
    SqliteStatement(const SqliteDatabase& db, const std::string& sql);
    ~SqliteStatement();
    SqliteStatement(const SqliteStatement&) = delete;
    SqliteStatement& operator=(const SqliteStatement&) = delete;

    // Parametrų numeracija prasideda nuo 1.
    void bind(int index, int value);
    void bind(int index, double value);
    void bind(int index, const std::string& value);

    bool step();    // true - gauta eilutė, false - užklausa baigta
    void reset();   // leidžia vykdyti tą pačią užklausą iš naujo

    // Stulpelių numeracija prasideda nuo 0.
    bool isNull(int column) const;
    int columnInt(int column) const;
    double columnDouble(int column) const;
    std::string columnText(int column) const;
};

// Transakcija: jei commit() nebuvo iškviestas, pakeitimai atšaukiami.
class SqliteTransaction {
    SqliteDatabase& db_;
    bool done_ = false;

public:
    explicit SqliteTransaction(SqliteDatabase& db);
    ~SqliteTransaction();
    SqliteTransaction(const SqliteTransaction&) = delete;
    SqliteTransaction& operator=(const SqliteTransaction&) = delete;

    void commit();
};
