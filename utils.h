#ifndef WEEKTEST_UTILISH_H
#define WEEKTEST_UTILISH_H


#include <QString>
#include <string>
#include "sqlite3.h"





void Show_Error(sqlite3* db, const std::string& place);
bool validAmount(QString &amount);
bool validDate(QString &date);







#endif //WEEKTEST_UTILISH_H