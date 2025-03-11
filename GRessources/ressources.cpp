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
    double prixValue = prix.toDouble();
    int quantiteValue = quantite.toInt();
    if (prixValue <= 0 || quantiteValue <= 0) {
        QMessageBox::warning(nullptr, "Valeurs invalides", "Le prix et la quantité doivent être des nombres positifs !");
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
void Ressource::tri(Ui::GRessources *ui)
{
    Connection c;


    QSqlQuery query(c.dbase);
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX FROM RESSOURCES ORDER BY PRIX ASC");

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
void Ressource::search(Ui::GRessources *ui)
{
    QString searchType = ui->lineEditSearch->text().trimmed();
    Connection c;
    c.dbase.open();
    QSqlQuery query;
    query.prepare("SELECT ID, TYPE, QUANTITE, PRIX FROM RESSOURCES WHERE TYPE = :type");
    query.bindValue(":type", searchType);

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


