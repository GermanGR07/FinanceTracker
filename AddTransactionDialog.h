#ifndef FINANCETRACKER_ADDTRANSACTIONDIALOG_H
#define FINANCETRACKER_ADDTRANSACTIONDIALOG_H




#include <QDialog>
#include "sqlite3.h"




QT_BEGIN_NAMESPACE
namespace Ui {
    class AddTransactionDialog;
}
QT_END_NAMESPACE


class AddTransactionDialog : public QDialog
{
    Q_OBJECT

    public:

        explicit AddTransactionDialog(sqlite3 *db, QWidget *parent = nullptr);
        ~AddTransactionDialog();



    private slots:
        void on_BtnAdd();
        void loadCategories();

    private:

        Ui::AddTransactionDialog *ui;
        QString amount;
        int category_id;
        QString description;
        QString date;
        sqlite3 *db;
        void applyStyle();


};




#endif //FINANCETRACKER_ADDTRANSACTIONDIALOG_H