#include "categories.h"
#include "utils.h"
#include <iostream>
#include <iomanip>




void Print_Categories(sqlite3 *db)
{
    sqlite3_stmt *stmt;


    if (sqlite3_prepare_v2(db,"SELECT * FROM categories;" ,-1,&stmt, nullptr ) != SQLITE_OK)
    {
        Show_Error(db, "Print_Categories prepare");
        return;
    }


    int columns = sqlite3_column_count(stmt);
    for (int i = 0; i < columns; i++)
    {
        std::cout <<std::setw(20) << sqlite3_column_name(stmt,i)  ;
    }
    std::cout << '\n';


    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        for (int i = 0; i < columns; i++)
        {
            const unsigned char* text = sqlite3_column_text(stmt, i);

            if (text)
                std::cout << std::setw(20) << text;

            else
                std::cout << std::setw(20) << "NULL";

        }
        std::cout << '\n';
    }

    sqlite3_finalize(stmt);
}




void Insert_Category(sqlite3 *db,QString name)
{

    sqlite3_stmt *stmt;
    std::string sql = "INSERT INTO categories (name) VALUES(?);";


    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK)
    {
        Show_Error(db, "Insert_Category prepare");
        return;
    }

    sqlite3_bind_text(stmt, 1, name.toUtf8().constData(), -1, SQLITE_TRANSIENT);

    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        Show_Error(db, "Insert_Category step");
        sqlite3_finalize(stmt);
        return;
    }


    sqlite3_finalize(stmt);
}


void Delete_Category(sqlite3 *db,int id)
{
    sqlite3_stmt *stmt;
    std::string sql = "DELETE FROM categories WHERE id = ?;";



    if (sqlite3_prepare_v2(db, sql.c_str(), -1, &stmt, nullptr) !=SQLITE_OK)
    {
        Show_Error(db, "Delete_Category prepare");
        return;
    }

    sqlite3_bind_int(stmt, 1, id);


    if (sqlite3_step(stmt) != SQLITE_DONE)
    {
        Show_Error(db, "Delete_Category step");
        sqlite3_finalize(stmt);
        return;
    }

    sqlite3_finalize(stmt);

}