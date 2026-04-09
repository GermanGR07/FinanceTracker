#ifndef FINANCETRACKER_CATEGORIESDIALOG_H
#define FINANCETRACKER_CATEGORIESDIALOG_H

#include <QDialog>
#include "sqlite3.h"

QT_BEGIN_NAMESPACE
namespace Ui {class CategoriesDialog;}
QT_END_NAMESPACE

class CategoriesDialog : public QDialog
{
    Q_OBJECT

    public:
    CategoriesDialog(sqlite3 *db,QWidget *parent = nullptr);
    ~CategoriesDialog();

    private slots:
    void LoadCategories();
    void on_BtnDelete_clicked();
    void on_BtnAdd_clicked();

    private:
    Ui::CategoriesDialog *ui;
    sqlite3 *db;


};
#endif //FINANCETRACKER_CATEGORIESDIALOG_H