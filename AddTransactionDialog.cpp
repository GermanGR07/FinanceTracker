#include "AddTransactionDialog.h"
#include <QDebug>
#include <QMessageBox>
#include "ui_AddTransactionDialog.h"
#include "transactions.h"
#include "utils.h"
#include <QIntValidator>
#include <QDateEdit>


//Нужен класс в котором лежат перменные которые и передешь класс с переменнами а не переменные


AddTransactionDialog::AddTransactionDialog(sqlite3 *db, QWidget* parent):QDialog(parent), ui(new Ui::AddTransactionDialog), db(db)
{
    ui->setupUi(this);
    applyStyle();
    connect(ui->BtnCancel,&QPushButton::clicked,this,&QDialog::reject);
    connect(ui->BtnAdd, &QPushButton::clicked, this,&AddTransactionDialog::on_BtnAdd );
    ui->lineEdit_amount->setValidator(new QIntValidator(1, 1000000, this));
    ui->dateEdit->setDisplayFormat("yyyy-MM-dd");
    ui->dateEdit->setCalendarPopup(true);

    loadCategories();
}


AddTransactionDialog::~AddTransactionDialog()
{
    delete ui;
}




void AddTransactionDialog::loadCategories()
{
    ui->comboBox->clear();
    ui->comboBox->addItem("Select category...", -1);
    ui->comboBox->setCurrentIndex(0);

    int rc;
    sqlite3_stmt *stmt = nullptr;


    if (sqlite3_prepare_v2(db,"SELECT id, name FROM categories",-1,&stmt,nullptr) != SQLITE_OK)
    {
        Show_Error(db,"loadCategories in AddTransactionsDialog");
        return;
    }


    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        int id = sqlite3_column_int(stmt, 0);
        QString name = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 1));

        ui->comboBox->addItem(name, id);
    }

    if (rc != SQLITE_DONE)
    {
        Show_Error(db, "step error in loadCategories");
    }


    sqlite3_finalize(stmt);

}



void AddTransactionDialog::on_BtnAdd()
{

    amount = ui->lineEdit_amount->text().trimmed();
    if (!validAmount(amount))
    {
        QMessageBox::warning(this, "Error", "Please enter correct amount");
        return;
    }

    description = ui->lineEdit_description->text().trimmed();
    if (description.trimmed().isEmpty()) description = "No description";


    date = ui->dateEdit->date().toString("yyyy-MM-dd");
    if (!validDate(date))
    {
        QMessageBox::warning(this,"Error", "Please enter date in format yyyy-MM-dd");
        return;
    }

    category_id = ui->comboBox->currentData().toInt();
    if (category_id == -1)
    {
        QMessageBox::warning(this, "Error", "Please select Category");
        return;
    }



    Insert_Transaction(db,amount,category_id,description,date);
    accept();
}




void AddTransactionDialog::applyStyle()
{
    this->setStyleSheet(
        "QDialog {"
        " background-color: #16181d;"
        " color: #f2f7f9;"
        "}"

        "QLineEdit, QComboBox, QDateEdit {"
        " background-color: #2a2a2a;"
        " color: #f2f7f9;"
        " border: 1px solid #3b4f5a;"
        " border-radius: 8px;"
        " padding: 8px 10px;"
        " min-height: 22px;"
        "}"

        "QLineEdit:focus, QComboBox:focus, QDateEdit:focus {"
        " border: 1px solid #4f7c8f;"
        "}"

        "QLineEdit::placeholder {"
        " color: #a8b3b8;"
        "}"

        "QComboBox {"
        " padding-right: 24px;"
        "}"

        "QComboBox::drop-down {"
        " subcontrol-origin: padding;"
        " subcontrol-position: top right;"
        " width: 24px;"
        " border: none;"
        "}"

        "QComboBox::down-arrow {"
        " image: none;"
        " border-left: 5px solid transparent;"
        " border-right: 5px solid transparent;"
        " border-top: 6px solid #dce7eb;"
        " margin-right: 8px;"
        "}"

        "QComboBox QAbstractItemView {"
        " background-color: #1c2328;"
        " color: #f2f7f9;"
        " border: 1px solid #3b4f5a;"
        " selection-background-color: #355968;"
        " selection-color: white;"
        "}"

        "QDateEdit::up-button, QDateEdit::down-button {"
        " width: 16px;"
        "}"

        "QDateEdit::up-arrow, QDateEdit::down-arrow {"
        " width: 8px;"
        " height: 8px;"
        "}"

        "QCalendarWidget {"
        " background-color: #1c2328;"
        " color: #f2f7f9;"
        "}"

        "QPushButton {"
        " background-color: #2b5368;"
        " color: #ffffff;"
        " border: 1px solid #18303c;"
        " border-radius: 10px;"
        " padding: 8px 16px;"
        " min-width: 80px;"
        "}"

        "QPushButton:hover {"
        " background-color: #35667f;"
        "}"

        "QPushButton:pressed {"
        " background-color: #214556;"
        "}"
    );
}