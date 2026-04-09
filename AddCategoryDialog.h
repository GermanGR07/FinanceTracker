//
// Created by German on 29.03.2026.
//

#ifndef FINANCETRACKER_ADDCATEGORYDIALOG_H
#define FINANCETRACKER_ADDCATEGORYDIALOG_H




#include <QDialog>
#include "sqlite3.h"

QT_BEGIN_NAMESPACE
namespace Ui{class AddCategoryDialog;}
QT_END_NAMESPACE

class AddCategoryDialog : public QDialog
{
    Q_OBJECT

    public:
    AddCategoryDialog(sqlite3 *db,QWidget *parent);
    ~AddCategoryDialog();

    private slots:
    void on_BtnAdd_clicked();
    void on_BtnCancel_clicked();

    private:
    Ui::AddCategoryDialog *ui;
    sqlite3 *db;
};


#endif //FINANCETRACKER_ADDCATEGORYDIALOG_H