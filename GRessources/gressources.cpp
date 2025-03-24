#include "gressources.h"
#include "./ui_gressources.h"
#include "connection.h"
#include <QMessageBox>
#include <QTimer>
#include <QDebug>

GRessources::GRessources(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::GRessources), R()
{
    ui->setupUi(this);

    // Initialize chat components

    // Connect UI buttons and signals
    connect(ui->tableView, &QTableView::doubleClicked, this, &GRessources::onRowDoubleClicked);
    connect(ui->tableView, &QTableWidget::cellClicked, this, &GRessources::onTableRowSelected);
    connect(ui->UPDATEButton, &QPushButton::clicked, this, &GRessources::on_UPDATEButton_clicked);
    connect(ui->pushButtonSort, &QPushButton::clicked, this, &GRessources::on_pushButtonSort_clicked);

    connect(ui->generatePDF, &QPushButton::clicked, [this]() { R.generatePDF(ui); });
    connect(ui->btnShowStatistics, &QPushButton::clicked, [this]() { R.generateStatistics(ui); });

    // Initial display of resources and statistics
    R.afficher(ui);
    if (!ui->frameStatistics->layout()) {
        QVBoxLayout *layout = new QVBoxLayout(ui->frameStatistics);
        ui->frameStatistics->setLayout(layout);
    }

    QTimer::singleShot(100, [this]() { R.generateStatistics(ui); });
    QTimer::singleShot(100, [this]() { R.afficher(ui); });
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

GRessources::~GRessources()
{
    delete ui;
}

// Adding Resources
void GRessources::on_ADDButton_clicked()
{
    R.ajout(ui);
    R.afficher(ui);
    R.generateStatistics(ui);
}

// Refreshing Resources
void GRessources::on_RefreshButton_clicked()
{
    R.afficher(ui);
    R.generateStatistics(ui);
}

// Handling Row Double-Click
void GRessources::onRowDoubleClicked(const QModelIndex &index)
{
    int row = index.row();
    QString id = ui->tableView->model()->data(ui->tableView->model()->index(row, 0)).toString();

    QMessageBox::StandardButton reply = QMessageBox::question(this, "Delete Ressource",
                                                              "Are you sure you want to delete this Ressource?", QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes && R.supprimer(id)) {
        QMessageBox::information(this, "Success", "Ressource deleted successfully.");
        on_RefreshButton_clicked();
    } else {
        QMessageBox::warning(this, "Error", "Failed to delete Ressource.");
    }
}

// Updating Resources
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

// Sorting Resources
void GRessources::on_pushButtonSort_clicked()
{
    ui->tableView->clearContents();
    R.tri(ui);
}

// Searching Resources
void GRessources::on_pushButtonSearch_clicked()
{
    ui->tableView->clearContents();
    R.search(ui);
}
