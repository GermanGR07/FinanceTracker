#include "utils.h"
#include <iostream>
#include "database.h"
#include "categories.h"
#include "transactions.h"
#include <Qt>
#include <QMessageBox>
#include <QDate>

void Show_Error(sqlite3* db, const std::string& place)
{
    std::cout << "Error in " << place << ": " << sqlite3_errmsg(db) << std::endl;
}

bool validAmount(QString &amount)
{

    if (amount.trimmed().isEmpty()) return false;

    bool ok;
    amount.toInt(&ok);

    if (!ok) return false;

    return true;
}


bool validDate(QString &date)
{
    if (date.trimmed().isEmpty()) return false;

    QDate parsedDate = QDate::fromString(date, "yyyy-MM-dd");

    if (!parsedDate.isValid()) return false;

    return true;
}
