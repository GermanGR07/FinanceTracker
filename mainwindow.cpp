#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "AddTransactionDialog.h"
#include "CategoriesDialog.h"
#include "utils.h"
#include "transactions.h"
#include <QMessageBox>
#include <QHeaderView>
//method solid !!!!1


MainWindow::MainWindow(sqlite3 *db, QWidget *parent): QMainWindow(parent), ui(new Ui::MainWindow), db(db)
{
    ui->setupUi(this);


    this->setStyleSheet(

    "QMainWindow {"
    " background: qlineargradient("
    "     x1:0, y1:0, x2:1, y2:1,"
    "     stop:0 #0f2027,"
    "     stop:0.5 #203a43,"
    "     stop:1 #2c5364"
    ");"
    "}"

    /* КНОПКИ */
    "QPushButton {"
    " background-color: #2b4a58;"
    " color: #f2f7f9;"
    " border: 1px solid #16242c;"
    " border-radius: 10px;"
    " padding: 10px;"
    " font-weight: 500;"
    "}"

    "QPushButton:hover {"
    " background-color: #3a6273;"
    "}"

    "QPushButton:pressed {"
    " background-color: #1c313b;"
    "}"

    /* ТАБЛИЦА */
    "QTableWidget {"
    " background-color: #132a34;"
    " color: #f2f7f9;"
    " gridline-color: #0b1418;"
    " border: 1px solid #0b1418;"
    "}"

    /* ОБЫЧНЫЕ ЯЧЕЙКИ */
    "QTableWidget::item {"
    " border: 1px solid #0f1b20;"
    "}"

    "QTableWidget::item:selected {"
    " background-color: #3f6577;"
    " color: white;"
    "}"

    /* ШАПКА ТАБЛИЦЫ */
    "QHeaderView::section {"
    " background-color: #1a313d;"
    " color: #ffffff;"
    " padding: 6px;"
    " border: 1px solid #0b1418;"
    "}"

    /* ЛЕВАЯ НУМЕРАЦИЯ СТРОК */
    "QTableCornerButton::section {"
    " background-color: #1a313d;"
    " border: 1px solid #0b1418;"
    "}"

    "QHeaderView {"
    " background-color: #1a313d;"
    "}"

    /* СКРОЛЛ */
    "QScrollBar:vertical {"
    " background: #10222b;"
    " width: 10px;"
    " border: none;"
    "}"

    "QScrollBar::handle:vertical {"
    " background: #355968;"
    " border-radius: 4px;"
    " min-height: 20px;"
    "}"

    "QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical {"
    " height: 0px;"
    "}"

    );


    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);



    LoadTransactions();
}

MainWindow::~MainWindow()
{
    delete ui;
}




void MainWindow::LoadTransactions()
{
    ui->tableWidget->setRowCount(0); // очистка таблицы


    sqlite3_stmt *stmt;

    if (sqlite3_prepare_v2(db,"SELECT t.id, t.amount, c.name, t.description,t.created_at FROM transactions t JOIN categories c ON t.category_id = c.id;",-1, &stmt, nullptr) != SQLITE_OK)
    {
        // обработка ошибки
        return;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW)
    {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        QString id = QString::number(sqlite3_column_int(stmt, 0));
        QString amount = QString::number(sqlite3_column_int(stmt, 1));
        QString category = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 2)));
        QString description = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 3)));
        QString date = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 4)));

        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(id));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(amount));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(category));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(description));
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(date));
    }

    sqlite3_finalize(stmt);
}



void MainWindow::on_BtnAdd_clicked()
{
    AddTransactionDialog dialog(db,this);

    if (dialog.exec() == QDialog::Accepted)
    {
        LoadTransactions();
    }

}

void MainWindow::on_BtnCategories_clicked()
{
    CategoriesDialog dialog(db,this);

    if (dialog.exec() == QDialog::Accepted)
    {
        LoadTransactions();
    }
}




void MainWindow::on_BtnDelete_clicked()
{
    int row = ui->tableWidget->currentRow();
    if (row < 0)
    {
        QMessageBox::warning(this,"Error","Please select a valid transaction id.");
        return;
    }



    QTableWidgetItem *item = ui->tableWidget->item(row, 0);
    if (!item)
    {
        QMessageBox::warning(this, "Error", "Invalid selection");
        return;
    }

    int id = item->text().toInt();


    Delete_Transaction(db,id);
    LoadTransactions();



}


