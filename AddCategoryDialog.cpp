//
// Created by German on 29.03.2026.
//

#include "AddCategoryDialog.h"
#include "ui_AddCategoryDialog.h"
#include "categories.h"

AddCategoryDialog::AddCategoryDialog(sqlite3* db, QWidget* parent):QDialog(parent), ui(new Ui::AddCategoryDialog), db(db)
{
    ui->setupUi(this);

}

AddCategoryDialog::~AddCategoryDialog()
{
    delete ui;
}

void AddCategoryDialog::on_BtnCancel_clicked()
{
    this->close();
}

void AddCategoryDialog::on_BtnAdd_clicked()
{
    QString name = ui->lineEdit->text();

    Insert_Category(db, name);

    accept();




}
