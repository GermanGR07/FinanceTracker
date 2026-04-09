#include "CategoriesDialog.h"
#include "ui_CategoriesDialog.h"
#include "utils.h"
#include <QMessageBox>
#include "categories.h"
#include "AddCategoryDialog.h"


CategoriesDialog::CategoriesDialog(sqlite3* db, QWidget* parent):QDialog(parent), ui(new Ui::CategoriesDialog), db(db)
{
    ui->setupUi(this);
    ui->tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableWidget->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    LoadCategories();

}

CategoriesDialog::~CategoriesDialog()
{
    delete ui;
}

void CategoriesDialog::LoadCategories()
{
    ui->tableWidget->setRowCount(0);

    int rc;
    sqlite3_stmt *stmt = nullptr;
    if (sqlite3_prepare_v2(db,"SELECT id, name FROM categories",    -1,&stmt,nullptr) != SQLITE_OK)
    {
        Show_Error(db, "prepare error in LoadCategories");
        return;
    }

    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        QString id = QString::number(sqlite3_column_int(stmt, 0));
        QString name = QString(reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1)));

        ui->tableWidget->setItem(row,0,new QTableWidgetItem(id));
        ui->tableWidget->setItem(row,1,new QTableWidgetItem(name));
    }

    if (rc != SQLITE_DONE)
    {
        Show_Error(db, "step error in loadCategories");
    }

    sqlite3_finalize(stmt);
}


void CategoriesDialog::on_BtnDelete_clicked()
{
    int row = ui->tableWidget->currentRow();

    if (row < 0)
    {
        QMessageBox::warning(this, "Error", "Select a category first");
        return;
    }

    QTableWidgetItem* item = ui->tableWidget->item(row, 0);
    if (!item)
    {
        QMessageBox::warning(this, "Error", "Invalid selection");
        return;
    }

    int id = item->text().toInt();

    Delete_Category(db, id);
    LoadCategories();
}

void CategoriesDialog::on_BtnAdd_clicked()
{
    AddCategoryDialog dialog (db, this);

    if (dialog.exec() == QDialog::Accepted)
    {
        LoadCategories();
    }

}


