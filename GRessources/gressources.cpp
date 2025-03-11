#include "gressources.h"
#include "./ui_gressources.h"
#include"connection.h"
#include<QMessageBox>

GRessources::GRessources(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::GRessources)
{
    ui->setupUi(this);

    connect(ui->tableView , &QTableView::doubleClicked , this , &GRessources::onRowDoubleClicked);
    connect(ui->tableView, &QTableWidget::cellClicked, this, &GRessources::onTableRowSelected);
     connect(ui->UPDATEButton, &QPushButton::clicked, this, &GRessources::on_UPDATEButton_clicked);

}

GRessources::~GRessources()
{
    delete ui;
}
void GRessources::on_ADDButton_clicked()
{
    R.ajout(ui);
}


void GRessources::on_RefreshButton_clicked()
{
    R.afficher(ui);
}
void GRessources::onRowDoubleClicked(const QModelIndex &index)
{
    int row = index.row();
    QString id = ui->tableView->model()->data(ui->tableView->model()->index(row, 0)).toString();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Delete Ressource",
                                  "Are you sure you want to delete this Ressource?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (R.supprimer(id)) {
            QMessageBox::information(this, "Success", "Ressource deleted successfully.");

            on_RefreshButton_clicked();
        } else {
            QMessageBox::warning(this, "Error", "Failed to delete Ressource.");
        }
    }
}
void GRessources::onTableRowSelected(int row, int column)
{
    Q_UNUSED(column); // Column is not needed

    // Get data from the selected row (assuming ID is in column 0)
    selectedRow = row;

    QString price = ui->tableView->item(row, 2)->text(); // Column 1: Price
    QString quantity = ui->tableView->item(row, 3)->text(); // Column 2: Quantity
    QString type = ui->tableView->item(row, 1)->text(); // Column 3: Type

    // Populate QLineEdits
    ui->lineEditPrix->setText(price);
    ui->lineEditQuantity->setText(quantity);
    ui->lineEditType->setText(type);
}




void GRessources::on_UPDATEButton_clicked()
{
    if (selectedRow == -1) {
        QMessageBox::warning(this, "Selection Error", "Please select a row first!");
        return;
    }

    // Get updated values from QLineEdit fields
    QString newPrice = ui->lineEditPrix->text();
    QString newQuantity = ui->lineEditQuantity->text();
    QString newType = ui->lineEditType->text();

    // Get the ID directly from the table
    QString id = ui->tableView->item(selectedRow, 0)->text(); // Column 0: ID

    // Update the QTableWidget
    ui->tableView->setItem(selectedRow, 2, new QTableWidgetItem(newPrice));
    ui->tableView->setItem(selectedRow, 3, new QTableWidgetItem(newQuantity));
    ui->tableView->setItem(selectedRow, 1, new QTableWidgetItem(newType));

    // Update the database
    bool test =R.update(newPrice , newQuantity , newType , id);
    if (test)
    {
        QMessageBox::information(this, "Success", "Data updated successfully!");

    }
    else{
        QMessageBox::critical(this, "Error", "Failed to update data: ");

    }
}

