
#include "transactions.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <limits>





void Insert_Transaction(sqlite3 *db,QString amount ,int category,QString description,QString date )
{

    std::string sql = "INSERT INTO transactions (amount, category_id, description, created_at) VALUES (?,?,?,?);";
    sqlite3_stmt *stmt;



    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        Show_Error(db, "Insert_Transaction prepare");
        return;
    }

    sqlite3_bind_int(stmt, 1, amount.toInt());
    sqlite3_bind_int(stmt, 2, category);

    sqlite3_bind_text(stmt, 3,
        description.toUtf8().constData(),
        -1, SQLITE_TRANSIENT);

    sqlite3_bind_text(stmt, 4,
        date.toUtf8().constData(),
        -1, SQLITE_TRANSIENT);


    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        Show_Error(db, "Insert_Transaction step");
        sqlite3_finalize(stmt);
        return;
    }


    sqlite3_finalize(stmt);

}




void Delete_Transaction(sqlite3 *db,int id)
{

    sqlite3_stmt *stmt;
    std::string sql = "DELETE FROM transactions WHERE id = ?;";


    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) !=SQLITE_OK)
    {
        Show_Error(db, "Delete_Transaction prepare");
        return;
    }
    sqlite3_bind_int(stmt, 1, id);


    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        Show_Error(db, "Delete_Transaction step");
        sqlite3_finalize(stmt);
        return;
    }

    sqlite3_finalize(stmt);

}


