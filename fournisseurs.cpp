#include "fournisseurs.h"

Fournisseurs::Fournisseurs()
{
    nom = "";
    adresse = "";
    email = "";
    tel = 0;
}
Fournisseurs::Fournisseurs(QString nom, QString adresse, QString email, int tel)
{
    this->nom = nom;
    this->adresse = adresse;
    this->email = email;
    this->tel = tel;
}

int Fournisseurs::getId() { return id; }
void Fournisseurs::setNom(QString val) { nom = val; }
QString Fournisseurs::getNom() { return nom; }
void Fournisseurs::setAdresse(QString val) { adresse = val; }
QString Fournisseurs::getAdresse() { return adresse; }
void Fournisseurs::setEmail(QString val) { email = val; }
QString Fournisseurs::getEmail() { return email; }
void Fournisseurs::setTel(int val) { tel = val; }
int Fournisseurs::getTel() { return tel; }

bool Fournisseurs::ajouter()
{
    QSqlQuery query;
    query.prepare("INSERT INTO FOURNISSEURS (NOM, ADRESSE, EMAIL, TEL) "
                  "VALUES (:nom, :adresse, :email, :tel)");
    query.bindValue(":nom", nom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":email", email);
    query.bindValue(":tel", tel);
    return query.exec();
}

bool Fournisseurs::modifier(int id, QString nom, QString adresse, QString email, int tel)
{
    QSqlQuery query;
    query.prepare("UPDATE FOURNISSEURS SET NOM = :nom, ADRESSE = :adresse, "
                  "EMAIL = :email, TEL = :tel WHERE ID = :id");
    query.bindValue(":nom", nom);
    query.bindValue(":adresse", adresse);
    query.bindValue(":email", email);
    query.bindValue(":tel", tel);
    query.bindValue(":id", id);
    return query.exec();
}

bool Fournisseurs::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM FOURNISSEURS WHERE ID = :id");
    query.bindValue(":id", id);
    return query.exec();
}

QSqlQueryModel *Fournisseurs::afficher()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM FOURNISSEURS");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}

QSqlQueryModel *Fournisseurs::trierParId()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM FOURNISSEURS order by id");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}

QSqlQueryModel *Fournisseurs::trierParNom()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM FOURNISSEURS order by NOM");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}

QSqlQueryModel *Fournisseurs::trierParPhone()
{
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT * FROM FOURNISSEURS order by TEL");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Adresse"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Email"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Téléphone"));
    return model;
}
