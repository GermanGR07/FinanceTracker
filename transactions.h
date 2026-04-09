#ifndef FINANCETRACKER_TRANSACTIONS_H
#define FINANCETRACKER_TRANSACTIONS_H




#include "sqlite3.h"
#include "QString"




void Print_Transactions(sqlite3* db);

void Insert_Transaction(sqlite3 *db,QString amount ,int category,QString description,QString date );

void Delete_Transaction(sqlite3* db,int id);

void Show_Transaction(sqlite3* db);




#endif //FINANCETRACKER_TRANSACTIONS_H