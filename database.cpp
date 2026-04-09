#include "database.h"
#include <iostream>




sqlite3* Open_Database(const std::string& filename)
{
    sqlite3* db;

    if (sqlite3_open(filename.c_str(), &db) != SQLITE_OK)
    {
        std::cout << "Can't open database " << sqlite3_errmsg(db) << std::endl;
        return nullptr;
    }

    return db;
}


void Enable_Foreign_Keys(sqlite3* db)
{
    sqlite3_exec(db, "PRAGMA foreign_keys = ON;", nullptr, nullptr, nullptr);
}

void Close_Database(sqlite3* db)
{
    sqlite3_close(db);
}