#include "projete.h"
#include <QSqlQuery>
#include <QDebug>

// Parameterized constructor

// Default constructor
Projet::Projet() : id(0), nom(""), budget(0.0), statut(""), dateDebut(QDate::currentDate()), dateFin(QDate::currentDate()) {}

// Method to add a project to the database
bool Projet::ajouter() {
    QSqlQuery query;
    QString res = QString::number(id);
    // Prepare the SQL query
    query.prepare("INSERT INTO PROJETARCHI.PROJET (ID, NOM, BUDGET, STATUT, DATE_DEBUT, DATE_FIN) "
                  "VALUES (:id, :nom, :budget, :statut, :dateDebut, :dateFin)");

    // Bind values to the query
    query.bindValue(":id", res);
    query.bindValue(":nom", nom);
    query.bindValue(":budget", budget); // Corrected typo from "budget" to "budget"
    query.bindValue(":statut", statut);
    query.bindValue(":dateDebut", dateDebut);
    query.bindValue(":dateFin", dateFin);

    // Execute the query
    if (query.exec()) {
        qDebug() << "Project added successfully!";
        return true;
    } else {
        qDebug() << "Failed to add project:" ;
        return false;
    }
}

// Getter methods
int Projet::getId() const { return id; }
QString Projet::getNom() const { return nom; }
QDate Projet::getDateDebut() const { return dateDebut; }
QDate Projet::getDateFin() const { return dateFin; }
double Projet::getBudget() const { return budget; }
QString Projet::getStatut() const { return statut; }

// Setter methods
void Projet::setId(int id) { this->id = id; }
void Projet::setNom(const QString &nom) { this->nom = nom; }
void Projet::setDateDebut(const QDate &dateDebut) { this->dateDebut = dateDebut; }
void Projet::setDateFin(const QDate &dateFin) { this->dateFin = dateFin; }
void Projet::setBudget(double budget) { this->budget = budget; }
void Projet::setStatut(const QString &statut) { this->statut = statut; }






































#include "ressources.h"
#include"connection.h"
#include "gressources.h"
#include <ui_gressources.h>
#include<QMessageBox>
Ressource::Ressource() {}

void Ressource::setPrix(int x)
{
    Prix=x;
}

void Ressource::setQuantity(int x)
{
    Quantity=x;
}
void Ressource::setType(std::string t)
{
    Type=t;
}
std::string Ressource::getType()
{
    return Type;
}
int Ressource::getID()
{
    return ID;
}
int Ressource::getPrix()
{
    return Prix;
}
int Ressource::getQuantity()
{
    return Quantity;
}
bool Ressource::supprimer(QString ID)
{
    QSqlQuery query;
    query.prepare("DELETE FROM RESSOURCES WHERE ID = :id");
    query.bindValue(":id", ID);

    if (!query.exec()) {
        qDebug() << "Delete error:" << query.lastError().text();
        return false;
    }
    return true;
}
void Ressource::ajout(Ui::GRessources *ui)
{
    QString type = ui->lineEditType->text();
    QString prix = ui->lineEditPrix->text();
    QString quantite = ui->lineEditQuantity->text();

    if (type.isEmpty() || prix.isEmpty() || quantite.isEmpty()) {
        QMessageBox::warning(nullptr, "Champs vides", "Veuillez remplir tous les champs !");
        return;
    }
    bool okPrix, okQuantite;
    double prixValue = prix.toDouble(&okPrix);
    int quantiteValue = quantite.toInt(&okQuantite);

    if (!okPrix || !okQuantite || prixValue < 0 || quantiteValue < 0) {
        QMessageBox::warning(nullptr, "Valeurs invalides", "Veuillez entrer des nombres valides pour le prix et la quantité !");
        return;
    }
    Connection c;
    c.dbase.open();

    QSqlQuery Query_Insert_Data(c.dbase);
    Query_Insert_Data.prepare("INSERT INTO RESSOURCES (TYPE, QUANTITE, PRIX) VALUES (:TYPE, :QUANTITE, :PRIX)");
    Query_Insert_Data.bindValue(":TYPE", type);
    Query_Insert_Data.bindValue(":QUANTITE", quantiteValue);
    Query_Insert_Data.bindValue(":PRIX", prixValue);

    if (!Query_Insert_Data.exec()) {
        QSqlDatabase::database().rollback(); // Rollback on error
        QMessageBox::critical(nullptr, "Erreur d'insertion", "Échec de l'insertion : " + Query_Insert_Data.lastError().text());
        c.dbase.close();
        return;
    }
    ui->lineEditPrix->clear();
    ui->lineEditQuantity->clear();
    ui->lineEditType->clear();

    c.dbase.close();

    QMessageBox::information(nullptr, "Succès", "Ressource ajoutée avec succès !");
}

void Ressource::afficher(Ui::GRessources *ui)
{
    Connection c;


    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX FROM RESSOURCES");

    if (query.exec()) {

        ui->tableView->setRowCount(0);
        int row = 0;
        while (query.next()) {
            ui->tableView->insertRow(row);
            ui->tableView->setItem(row, 0, new QTableWidgetItem(QString::number(query.value("ID").toInt())));
            ui->tableView->setItem(row, 1, new QTableWidgetItem(query.value("TYPE").toString()));
            ui->tableView->setItem(row, 2, new QTableWidgetItem(QString::number(query.value("PRIX").toInt())));
            ui->tableView->setItem(row, 3, new QTableWidgetItem(QString::number(query.value("QUANTITE").toInt())));

            qDebug() << query.value("ID").toInt() << query.value("PRIX").toInt() << query.value("QUANTITE").toInt() << query.value("TYPE").toString();

            row++;
        }
    } else {
        qDebug() << "Query execution failed:" << query.lastError().text();
    }

    c.dbase.close();
}

bool Ressource::update(QString newPrice , QString newQuantity , QString newType , QString id)
{
    QSqlQuery query;
    query.prepare("UPDATE RESSOURCES SET PRIX = :PRIX, QUANTITE = :QUANTITE, TYPE = :TYPE WHERE ID = :ID");
    query.bindValue(":PRIX", newPrice);
    query.bindValue(":QUANTITE", newQuantity);
    query.bindValue(":TYPE", newType);
    query.bindValue(":ID", id);

    if (query.exec()) {
        return true;
    } else {
        return false;
    }
}



