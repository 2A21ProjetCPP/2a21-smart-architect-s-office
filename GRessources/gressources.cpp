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
    connect(ui->pushButtonSort, &QPushButton::clicked, this, &GRessources::on_pushButtonSort_clicked);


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
    Q_UNUSED(column);

    selectedRow = row;

    QString price = ui->tableView->item(row, 2)->text();
    QString quantity = ui->tableView->item(row, 3)->text();
    QString type = ui->tableView->item(row, 1)->text();
    ui->lineEditPrix->setText(price);
    ui->lineEditQuantity->setText(quantity);
    ui->lineEditType->setText(type);
}




void GRessources::on_UPDATEButton_clicked()
{
    if (selectedRow == -1) {
        QMessageBox::warning(this, "Erreur de sélection", "Veuillez sélectionner une ligne d'abord !");
        return;
    }
    QString newType = ui->lineEditType->text();
    QString newPrice = ui->lineEditPrix->text();
    QString newQuantity = ui->lineEditQuantity->text();
    if (newType.isEmpty() || newPrice.isEmpty() || newQuantity.isEmpty()) {
        QMessageBox::warning(this, "Champs vides", "Veuillez remplir tous les champs !");
        return;
    }
    double priceValue = newPrice.toDouble();
    int quantityValue = newQuantity.toInt();

    if (priceValue <= 0 || quantityValue <= 0) {
        QMessageBox::warning(this, "Valeurs invalides", "Le prix et la quantité doivent être des nombres positifs !");
        return;
    }
    QString id = ui->tableView->item(selectedRow, 0)->text();
    ui->tableView->setItem(selectedRow, 1, new QTableWidgetItem(newType));
    ui->tableView->setItem(selectedRow, 2, new QTableWidgetItem(newPrice));
    ui->tableView->setItem(selectedRow, 3, new QTableWidgetItem(newQuantity));
    bool success = R.update(newPrice, newQuantity, newType, id);
    if (success) {
        QMessageBox::information(this, "Succès", "Données mises à jour avec succès !");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la mise à jour des données !");
    }
}

void GRessources::on_pushButtonSort_clicked()
{
    ui->tableView->clearContents();
    R.tri(ui);
}



void GRessources::on_pushButtonSearch_clicked()
{
    ui->tableView->clearContents();
    R.search(ui);
}

