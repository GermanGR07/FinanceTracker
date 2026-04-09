#ifndef FINANCETRACKER_DATABASE_H
#define FINANCETRACKER_DATABASE_H




#include "sqlite3.h"
#include <string>




sqlite3* Open_Database(const std::string& filename);

void Enable_Foreign_Keys(sqlite3* db);

void Close_Database(sqlite3* db);




#endif //FINANCETRACKER_DATABASE_H