#include "fournisseurs.h"
#include <QSqlError>
#include <QDateTime>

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

bool Fournisseurs::getFournisseurById(const QString &id, QString &nom, QString &adresse, QString &email, QString &tel, QString &errorMsg)
{
    QSqlQuery qry;
    qry.prepare("SELECT * FROM FOURNISSEURS WHERE ID = :id");
    qry.bindValue(":id", id);

    if (!qry.exec()) {
        errorMsg = qry.lastError().text();
        return false;
    }

    if (qry.next()) {
        nom     = qry.value(1).toString();
        adresse = qry.value(2).toString();
        email   = qry.value(3).toString();
        tel     = qry.value(4).toString();
        return true;
    } else {
        errorMsg = "Aucun fournisseur trouvé avec cet ID.";
        return false;
    }
}
#include <QPdfWriter>
#include <QPainter>
#include <QSqlQuery>
#include <QSqlError>

bool Fournisseurs::exportListeFournisseursPDF(const QString &filePath, QString &errorMsg)
{
    QPdfWriter pdf(filePath);
    QPainter painter(&pdf);
    int i = 4000;

    painter.drawPixmap(QRect(100,100,2500,2500), QPixmap("C:/maquette.png"));
    painter.drawText(900,650,"MAQUETTE PLUS");
    painter.setPen(Qt::red);
    painter.setFont(QFont("Time New Roman", 25));
    painter.drawText(3000,1400,"Fournisseur list");
    painter.setPen(Qt::black);
    painter.setFont(QFont("Time New Roman", 15));
    painter.drawRect(100,100,9400,2500);
    painter.drawRect(100,3000,9400,500);
    painter.setFont(QFont("Time New Roman", 9));
    painter.drawText(300,3300,"ID");
    painter.drawText(2000,3300,"Nom");
    painter.drawText(4000,3300,"Adresse");
    painter.drawText(5600,3300,"Email");
    painter.drawText(7000,3300,"Tel");
    painter.drawRect(100,3000,9400,10700);

    QSqlQuery query;
    if (!query.exec("SELECT * FROM FOURNISSEURS")) {
        errorMsg = query.lastError().text();
        return false;
    }

    while (query.next()) {
        painter.drawText(300, i, query.value(0).toString());
        painter.drawText(2000, i, query.value(1).toString());
        painter.drawText(4000, i, query.value(2).toString());
        painter.drawText(5600, i, query.value(3).toString());
        painter.drawText(7000, i, query.value(4).toString());
        i += 500;
    }

    painter.end();
    return true;
}
QSqlQueryModel* Fournisseurs::rechercherFournisseurs(const QString &critere)
{
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery* query = new QSqlQuery();

    QString search = "%" + critere + "%";
    query->prepare("SELECT * FROM FOURNISSEURS WHERE ID LIKE :crit OR NOM LIKE :crit OR EMAIL LIKE :crit OR TEL LIKE :crit");
    query->bindValue(":crit", search);

    if (query->exec()) {
        model->setQuery(*query);
        return model;
    } else {
        delete model;
        delete query;
        return nullptr;
    }
}
QVariantMap Fournisseurs::getFournisseurParID(int id)
{
    QVariantMap result;
    QSqlQuery query;
    query.prepare("SELECT * FROM fournisseurs WHERE id = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        result["id"] = query.value(0);
        result["nom"] = query.value(1);
        result["adresse"] = query.value(2);
        result["email"] = query.value(3);
        result["tel"] = query.value(4);
    }
    return result;
}
//arduino//
bool Fournisseurs::checkInFournisseur(int id, QString &nom, QString &time, QString &errorMsg) {
    QSqlQuery query;
    query.prepare("SELECT NOM FROM FOURNISSEURS WHERE ID = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        errorMsg = query.lastError().text();
        return false;
    }

    if (!query.next()) {
        errorMsg = "Aucun fournisseur trouvé avec cet ID.";
        return false;
    }

    // Nom trouvé
    nom = query.value(0).toString();
    time = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    // Insérer dans CHECKIN
    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO CHECKIN (ID_FOURNISEUR, time) VALUES (:id, :time)");
    insertQuery.bindValue(":id", id);
    insertQuery.bindValue(":time", time);

    if (!insertQuery.exec()) {
        errorMsg = insertQuery.lastError().text();
        return false;
    }

    return true;
}
