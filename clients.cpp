#include "clients.h"
#include <QSqlQuery>
#include <QSqlQueryModel>

Clients::Clients() {
    nom = "";
    prenom = "";
    email = "";
    dateContrat = "";
    tel = 0;
}

Clients::Clients(QString nom, QString prenom, QString email, int tel, QString dateContrat) {
    this->nom = nom.toUpper();
    this->prenom = prenom.toUpper();
    this->email = email;
    this->dateContrat = dateContrat;
    this->tel = tel;
}

int Clients::getId() { return id; }
void Clients::setNom(QString val) { nom = val; }
QString Clients::getNom() { return nom; }
void Clients::setPrenom(QString val) { prenom = val; }
QString Clients::getPrenom() { return prenom; }
void Clients::setEmail(QString val) { email = val; }
QString Clients::getEmail() { return email; }
void Clients::setDateContrat(QString val) { dateContrat = val; }
QString Clients::getDateContrat() { return dateContrat; }
void Clients::setTel(int val) { tel = val; }
int Clients::getTel() { return tel; }

bool Clients::ajouter() {
    QSqlQuery query;
    query.prepare("INSERT INTO CLIENTS (NOM, PRENOM, EMAIL, DATE_CONTRAT, TEL) VALUES (:nom, :prenom, :email,:dateContrat, :tel)");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":dateContrat", dateContrat);
    query.bindValue(":tel", tel);
    return query.exec();
}
bool Clients::modifier(int id, QString nom, QString prenom, QString email, int tel, QString dateContrat) {
    QSqlQuery query;    query.prepare("UPDATE CLIENTS SET NOM = :nom, PRENOM = :prenom, EMAIL = :email, DATE_CONTRAT = :dateContrat, TEL = :tel WHERE ID = :id");

    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":dateContrat", dateContrat);
    query.bindValue(":tel", tel);
    return query.exec();
}

bool Clients::supprimer(int id) {
    QSqlQuery query;
    query.prepare("DELETE FROM CLIENTS WHERE ID = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel* Clients::afficher() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM CLIENTS");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Date Contrat"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}

QSqlQueryModel* Clients::trieId() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM CLIENTS ORDER by id");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Date Contrat"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}

QSqlQueryModel* Clients::trieFirst() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM CLIENTS order by prenom");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Date Contrat"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}

QSqlQueryModel* Clients::trieLast() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM CLIENTS order by nom");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Date Contrat"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}


QSqlQueryModel* Clients::avoir() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery(R"(
SELECT clients.nom AS nomclient, projet.nom AS nomprojet
    FROM avoir
    JOIN clients ON avoir.idclient = clients.id
    JOIN projet ON avoir.idprojet = projet.id
)");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Nom client"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom Projet"));
    return model;
}
