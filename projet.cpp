#include "projet.h"
//#include "gprojet.h"
#include "ui_projet.h"
#include "connection.h"
#include <QMessageBox>
#include <QDebug>

Projet::Projet() {}

void Projet::setNom(QString x) { nom = x; }
void Projet::setDateDebut(QDate x) { dateDebut = x; }
void Projet::setDateFin(QDate x) { dateFin = x; }
void Projet::setBudget(double x) { budget = x; }
void Projet::setStatut(std::string t) { statut = t; }

std::string Projet::getStatut() { return statut; }
int Projet::getID() { return ID; }
QString Projet::getNom() { return nom; }
double Projet::getBudget() { return budget; }
QDate Projet::getDateDebut() { return dateDebut; }
QDate Projet::getDateFin() { return dateFin; }

bool Projet::supprimer(QString ID)
{
    QSqlQuery query;
    query.prepare("DELETE FROM PROJET WHERE ID = :id");
    query.bindValue(":id", ID);

    if (!query.exec()) {
        qDebug() << "Delete error:" << query.lastError().text();
        return false;
    }
    return true;
}
void Projet::ajout(Ui::projet *ui) {
    QString nom = ui->nom->text();
    QString budget = ui->budget->text();
    QString statut = ui->statue->text();
    QDate dateDebut = ui->date_deb->date();
    QDate dateFin = ui->date_fin->date();

    if (nom.isEmpty() || budget.isEmpty() || statut.isEmpty()) {
        QMessageBox::warning(nullptr, "Champs vides", "Veuillez remplir tous les champs !");
        return;
    }
    if (statut != "terminé" && statut != "en cours") {
        QMessageBox::warning(nullptr, "Statut invalide", "Le statut doit être 'terminé' ou 'en cours' !");
        return;
    }

    bool ok;
    double budgetValue = budget.toDouble(&ok);
    if (!ok || budgetValue <= 0) {
        QMessageBox::warning(nullptr, "Budget invalide", "Le budget doit être un nombre positif !");
        return;
    }

    if (dateDebut > dateFin) {
        QMessageBox::warning(nullptr, "Date invalide", "La date de début doit être avant la date de fin !");
        return;
    }
    if (dateDebut == dateFin) {
        QMessageBox::warning(nullptr, "Date invalide", "La date de début et la date de fin ne peuvent pas être identiques !");
        return;
    }

    Connection c;
    if (!c.createconnect()) {
        QMessageBox::critical(nullptr, "Erreur de connexion", "Impossible de se connecter à la base de données !");
        return;
    }

    // Fetch the maximum ID from the table
    QSqlQuery queryMaxId(c.dbase);
    queryMaxId.prepare("SELECT MAX(ID) FROM PROJET");
    if (!queryMaxId.exec() || !queryMaxId.next()) {
        QMessageBox::critical(nullptr, "Erreur", "Impossible de récupérer le dernier ID !");
        return;
    }
    int newId = queryMaxId.value(0).toInt() + 1; // Increment the maximum ID by 1

    // Prepare and execute the INSERT query
    QSqlQuery Query_Insert_Data(c.dbase);
    Query_Insert_Data.prepare("INSERT INTO PROJET (ID, NOM, BUDGET, STATUE, DATE_DEBUT, DATE_FIN) "
                              "VALUES (:ID, :NOM, :BUDGET, :STATUE, TO_DATE(:DATE_DEBUT, 'YYYY-MM-DD'), TO_DATE(:DATE_FIN, 'YYYY-MM-DD'))");

    Query_Insert_Data.bindValue(":ID", newId); // Bind the new ID
    Query_Insert_Data.bindValue(":NOM", nom);
    Query_Insert_Data.bindValue(":BUDGET", budgetValue);
    Query_Insert_Data.bindValue(":STATUE", statut);
    Query_Insert_Data.bindValue(":DATE_DEBUT", dateDebut.toString("yyyy-MM-dd"));
    Query_Insert_Data.bindValue(":DATE_FIN", dateFin.toString("yyyy-MM-dd"));

    if (!Query_Insert_Data.exec()) {
        QMessageBox::critical(nullptr, "Erreur d'insertion", "Échec de l'insertion : " + Query_Insert_Data.lastError().text());
        return;
    }

    // Clear input fields
    ui->nom->clear();
    ui->budget->clear();
    ui->statue->clear();
    ui->date_deb->setDate(QDate::currentDate());
    ui->date_fin->setDate(QDate::currentDate());

    QMessageBox::information(nullptr, "Succès", "Projet ajouté avec succès !");
}

void Projet::afficher(Ui::projet *ui) {
    Connection c;
    if (!c.createconnect()) {
        QMessageBox::critical(nullptr, "Erreur de connexion", "Impossible de se connecter à la base de données !");
        return;
    }

    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, NOM, BUDGET, STATUE, TO_CHAR(DATE_DEBUT, 'YYYY-MM-DD') AS DATE_DEBUT, TO_CHAR(DATE_FIN, 'YYYY-MM-DD') AS DATE_FIN FROM PROJET");

    if (query.exec()) {
        ui->tp->setRowCount(0);
        int row = 0;

        while (query.next()) {
            ui->tp->insertRow(row);

            ui->tp->setItem(row, 0, new QTableWidgetItem(QString::number(query.value("ID").toInt())));
            ui->tp->setItem(row, 1, new QTableWidgetItem(query.value("NOM").toString()));
            ui->tp->setItem(row, 2, new QTableWidgetItem(QString::number(query.value("BUDGET").toDouble(), 'f', 2)));
            ui->tp->setItem(row, 3, new QTableWidgetItem(query.value("STATUE").toString()));
            ui->tp->setItem(row, 4, new QTableWidgetItem(query.value("DATE_DEBUT").toString()));
            ui->tp->setItem(row, 5, new QTableWidgetItem(query.value("DATE_FIN").toString()));

            row++;
        }
    } else {
        qDebug() << "Query execution failed:" << query.lastError().text();
    }
}

bool Projet::update(QString newBudget, QString newDateFin, QString newNom, QString newDateDebut, QString newStatut, QString id) {
    // Open database connection
    Connection c;
    if (!c.createconnect()) {
        QMessageBox::critical(nullptr, "Erreur de connexion", "Impossible de se connecter à la base de données !");
        return false;
    }


    // Prepare the UPDATE query
    QSqlQuery query(c.dbase);
    query.prepare("UPDATE PROJET SET NOM = :NOM, BUDGET = :BUDGET, STATUE = :STATUE, "
                  "DATE_DEBUT = TO_DATE(:DATE_DEBUT, 'YYYY-MM-DD'), DATE_FIN = TO_DATE(:DATE_FIN, 'YYYY-MM-DD') "
                  "WHERE ID = :ID");

    // Bind values to the query
    query.bindValue(":NOM", newNom);
    query.bindValue(":BUDGET", newBudget.toDouble()); // Convert budget to double
    query.bindValue(":STATUE", newStatut);
    query.bindValue(":DATE_DEBUT", newDateDebut); // Already in yyyy-MM-dd format
    query.bindValue(":DATE_FIN", newDateFin);     // Already in yyyy-MM-dd format
    query.bindValue(":ID", id.toInt()); // Convert ID to integer

    // Execute the query
    if (!query.exec()) {
        qDebug() << "Update error:" << query.lastError().text();
        QMessageBox::critical(nullptr, "Erreur de mise à jour", "Échec de la mise à jour : " + query.lastError().text());
        return false;
    }

    // Close the database connection
    c.dbase.close();

    // Show success message
    QMessageBox::information(nullptr, "Succès", "Projet mis à jour avec succès !");
    return true;
}
