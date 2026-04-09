#ifndef WEEKTEST_CATEGORIES_H
#define WEEKTEST_CATEGORIES_H




#include "sqlite3.h"
#include <QString>





void Print_Categories(sqlite3* db);

void Insert_Category(sqlite3* db,QString name);

void Delete_Category(sqlite3* db,int id);
#endif //WEEKTEST_CATEGORIES_H