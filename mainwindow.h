#ifndef FINANCETRACKER_MAINWINDOW_H
#define FINANCETRACKER_MAINWINDOW_H




#include <QMainWindow>
#include "sqlite3.h"




QT_BEGIN_NAMESPACE
namespace Ui{class MainWindow;}
QT_END_NAMESPACE


class MainWindow : public QMainWindow
{
    Q_OBJECT

    public:

       explicit MainWindow(sqlite3 *db, QWidget *parent = nullptr);
        ~MainWindow();



    private slots:
    void on_BtnAdd_clicked();
    void on_BtnDelete_clicked();
    void on_BtnCategories_clicked();

    private:

        Ui::MainWindow *ui;
        sqlite3 *db;
        void LoadTransactions();

};




#endif //FINANCETRACKER_MAINWINDOW_H

