#include "projet.h"
#include "gprojet.h"
//#include "connection.h"
#include "ui_projet.h"

#include <QMessageBox>

GProjet::GProjet(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::projet)
{
    ui->setupUi(this);

    connect(ui->tp, &QTableWidget::cellClicked, this, &GProjet::onTableRowSelected);
    connect(ui->tp, &QTableWidget::doubleClicked, this, &GProjet::onRowDoubleClicked);
    connect(ui->up, &QPushButton::clicked, this, &GProjet::on_up_clicked);
    //connect(ui->pushButtonSort, &QPushButton::clicked, this, &GProjet::on_pushButtonSort_clicked);
    ui->rightmenu->setParent(ui->affichage); // Set parent to affichage
    ui->rightmenu->setGeometry(200,-20, ui->affichage->width(), ui->affichage->height()); // Match size and position

    // Connect buttons to show the corresponding pages
    connect(ui->stat, &QPushButton::clicked, this, &GProjet::showStatPage);
    connect(ui->mail, &QPushButton::clicked, this, &GProjet::showMailPage);
}

GProjet::~GProjet()
{
    delete ui;
}

void GProjet::on_add_clicked()
{
    P.ajout(ui);
}

void GProjet::on_ref_clicked()
{
    P.afficher(ui);
}

void GProjet::onRowDoubleClicked(const QModelIndex &index) {
    // Get the selected row from the index
    int row = index.row();

    // Ensure the row is valid
    if (row < 0 || row >= ui->tp->rowCount()) {
        QMessageBox::warning(this, "Erreur de sélection", "Veuillez sélectionner une ligne valide !");
        return;
    }

    // Get the ID from the selected row (assuming 'ID' is in column 0)
    QString id = ui->tp->item(row, 0)->text();

    // Ask for confirmation before deleting
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, tr("Supprimer Projet"),
                                  tr("Êtes-vous sûr de vouloir supprimer ce projet ?"),
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        // Attempt to delete the project
        if (P.supprimer(id)) {
            QMessageBox::information(this, tr("Succès"), tr("Projet supprimé avec succès."));
            on_ref_clicked();  // Refresh the table after deletion
        } else {
            QMessageBox::critical(this, tr("Erreur"), tr("Échec de la suppression du projet."));
        }
    }
}

void GProjet::onTableRowSelected(int row, int column)
{
    Q_UNUSED(column);

    selectedRow = row;

    // Accessing the data from the table's cells
    QString budget = ui->tp->item(row, 2)->text();  // Column 2 for budget
    QString statut = ui->tp->item(row, 3)->text();  // Column 3 for statut
    QString nom = ui->tp->item(row, 1)->text();  // Column 1 for name

    // Setting the values into the line edits
    ui->budget->setText(budget);
    ui->statue->setText(statut);
    ui->nom->setText(nom);
}

void GProjet::on_up_clicked() {
    // Check if a row is selected
    if (selectedRow == -1 || selectedRow >= ui->tp->rowCount()) {
        QMessageBox::warning(this, "Erreur de sélection", "Veuillez sélectionner une ligne valide !");
        return;
    }

    // Get input values from the UI
    QString newBudget = ui->budget->text();  // Get the new budget from line edit
    QString newDateDebut = ui->date_deb->text();  // Get the start date from line edit (dd/MM/yyyy)
    QString newDateFin = ui->date_fin->text();  // Get the end date from line edit (dd/MM/yyyy)
    QString newNom = ui->nom->text();  // Get the project name from line edit
    QString newStatut = ui->statue->text();  // Get the statut from line edit

    // Validate inputs
    if (newBudget.isEmpty() || newDateDebut.isEmpty() || newDateFin.isEmpty() || newNom.isEmpty() || newStatut.isEmpty()) {
        QMessageBox::warning(this, "Champs vides", "Veuillez remplir tous les champs !");
        return;
    }

    // Validate budget
    bool budgetOk;
    double budgetValue = newBudget.toDouble(&budgetOk);
    if (!budgetOk || budgetValue <= 0) {
        QMessageBox::warning(this, "Valeurs invalides", "Le budget doit être un nombre positif !");
        return;
    }

    // Validate and convert dates from dd/MM/yyyy to yyyy-MM-dd
    QDate dateDebut = QDate::fromString(newDateDebut, "dd/MM/yyyy");
    QDate dateFin = QDate::fromString(newDateFin, "dd/MM/yyyy");

    if (!dateDebut.isValid() || !dateFin.isValid()) {
        QMessageBox::warning(this, "Date invalide", "Le format de la date doit être dd/MM/yyyy !");
        return;
    }

    // Ensure the start date is before the end date
    if (dateDebut > dateFin) {
        QMessageBox::warning(this, "Date invalide", "La date de début doit être avant la date de fin !");
        return;
    }

    // Convert dates to yyyy-MM-dd format for the database
    QString dbDateDebut = dateDebut.toString("yyyy-MM-dd");
    QString dbDateFin = dateFin.toString("yyyy-MM-dd");

    // Get the project ID from the selected row
    QString id = ui->tp->item(selectedRow, 0)->text();

    // Call the update method to update the database
    bool success = P.update(newBudget, dbDateFin, newNom, dbDateDebut, newStatut, id);

    if (success) {
        // Refresh the table to reflect the updated data
        P.afficher(ui);

        // Clear input fields
        ui->budget->clear();
        ui->date_deb->clear();
        ui->date_fin->clear();
        ui->nom->clear();
        ui->statue->clear();

        QMessageBox::information(this, "Succès", "Données mises à jour avec succès !");
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la mise à jour des données !");
    }
}

void GProjet::toggleRightMenu()
{
    // Toggle the visibility of the right menu
    if (ui->rightmenu->isVisible()) {
        ui->rightmenu->hide(); // Hide the right menu
    } else {
        // Move the right menu to a specific position
        int x = 200; // X coordinate (right side of the window)
        int y = -20; // Y coordinate (top of the window)
        int width = ui->rightmenu->width(); // Keep the current width
        int height = this->height(); // Full height of the window

        // Set the new geometry (position and size) of the right menu
        ui->rightmenu->setGeometry(x, y, width, height);

        // Ensure the right menu is visible
        ui->rightmenu->show();
    }
}

void GProjet::showStatPage()
{
    // Show the stat page in the right menu
    QStackedWidget *stackedWidget = ui->rightmenu->findChild<QStackedWidget*>();
    if (stackedWidget) {
        stackedWidget->setCurrentIndex(0); // Index 0 is the stat page
        toggleRightMenu(); // Toggle the visibility of the right menu
    } else {
        qDebug() << "Stacked widget not found in right menu!";
    }
}

void GProjet::showMailPage()
{
    // Show the mail page in the right menu
    QStackedWidget *stackedWidget = ui->rightmenu->findChild<QStackedWidget*>();
    if (stackedWidget) {
        stackedWidget->setCurrentIndex(1); // Index 1 is the mail page
        toggleRightMenu(); // Toggle the visibility of the right menu
    } else {
        qDebug() << "Stacked widget not found in right menu!";
    }
}
