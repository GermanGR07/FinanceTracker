#include <iostream>
#include "sqlite3.h"
#include "utils.h"
#include "database.h"
#include "categories.h"
#include "transactions.h"
#include <QApplication>
#include "mainwindow.h"




int main(int argc, char * argv[]) {

    sqlite3* db = Open_Database("FinanceTracker.db");
    Enable_Foreign_Keys(db);


    QApplication app(argc,argv);

    MainWindow window(db);
    window.show();


    int result = app.exec();//!!!!!!
    Close_Database(db);
    return result;
}