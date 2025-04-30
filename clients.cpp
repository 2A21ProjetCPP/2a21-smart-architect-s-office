#include "clients.h"
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlError>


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
bool Clients::ajouterAvecProjet(int idProjet)
{
    QSqlQuery query;
    query.prepare("INSERT INTO CLIENTS (NOM, PRENOM, EMAIL, DATE_CONTRAT, TEL) "
                  "VALUES (:nom, :prenom, :email, :dateContrat, :tel)");
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":dateContrat", dateContrat);
    query.bindValue(":tel", tel);

    if (!query.exec()) {
        qDebug() << "❌ Erreur ajout client :" << query.lastError().text();
        return false;
    }

    // Récupération de l'ID du client ajouté
    QSqlQuery lastIdQuery("SELECT MAX(ID) FROM CLIENTS");
    int idClient = 0;
    if (lastIdQuery.next()) {
        idClient = lastIdQuery.value(0).toInt();
    } else {
        qDebug() << "❌ Erreur récupération ID client.";
        return false;
    }

    // Insertion dans AVOIR
    QSqlQuery assoc;
    assoc.prepare("INSERT INTO AVOIR (IDPROJET, IDCLIENT) VALUES (:idProjet, :idClient)");
    assoc.bindValue(":idProjet", idProjet);
    assoc.bindValue(":idClient", idClient);

    if (!assoc.exec()) {
        qDebug() << "❌ Erreur association projet-client :" << assoc.lastError().text();
        return false;
    }

    return true;
}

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
        SELECT
            c.NOM AS NOM_CLIENT,
            c.PRENOM AS PRENOM_CLIENT,
            p.NOM AS NOM_PROJET
        FROM
            CLIENTS c
        JOIN
            AVOIR v ON c.ID = v.IDCLIENT
        JOIN
            PROJET p ON p.ID = v.IDPROJET
    )");

    model->setHeaderData(0, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Projet"));
    return model;
}
#include <QMessageBox> // Assurez-vous d'inclure ceci
//arduino
QStringList Clients::verifierQuantiteZero()
{
    QStringList idsAvecQuantiteZero;
    QSqlQuery query;

    if (!query.exec("SELECT ID, QUANTITE FROM RESSOURCES")) {
        qDebug() << "❌ Erreur SQL:" << query.lastError().text();
        return idsAvecQuantiteZero;
    }

    while (query.next()) {
        QString id = query.value("ID").toString();
        double quantite = query.value("QUANTITE").toDouble();

        qDebug() << "🔎 ID:" << id << "| QUANTITE:" << quantite;

        if (quantite == 0) {
            qDebug() << "⚠️ Quantité nulle pour l'ID:" << id;
            idsAvecQuantiteZero << id;
        }
    }

    qDebug() << "✅ IDs avec quantité 0:" << idsAvecQuantiteZero;
    return idsAvecQuantiteZero;
}
// stat
QMap<int, int> Clients::statistiquesContratsParMois()
{
    QMap<int, int> rendezvousByMonth;
    QSqlQuery query("SELECT DATE_CONTRAT FROM CLIENTS");

    while (query.next()) {
        QString dateStr = query.value(0).toString();
        QDate date = QDate::fromString(dateStr, "dd/MM/yyyy");  // ou adapte si ton format est "yyyy-MM-dd"

        if (date.isValid()) {
            int month = date.month();
            rendezvousByMonth[month]++;
        } else {
            qDebug() << "Date invalide:" << dateStr;
        }
    }

    return rendezvousByMonth;
}

bool Clients::recupererClientParId(int id, QString &nom, QString &prenom, QString &email, QString &dateContrat, QString &tel)
{
    QSqlQuery query;
    query.prepare("SELECT * FROM CLIENTS WHERE ID = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        nom = query.value(1).toString();
        prenom = query.value(2).toString();
        email = query.value(3).toString();
        dateContrat = query.value(4).toString();
        tel = query.value(5).toString();
        return true;
    } else {
        qDebug() << "❌ Client non trouvé pour ID:" << id << "|" << query.lastError().text();
        return false;
    }
}
QMap<int, QString> Clients::recupererListeProjets()
{
    QMap<int, QString> projets;
    QSqlQuery query("SELECT ID, NOM FROM PROJET");

    while (query.next()) {
        int id = query.value(0).toInt();
        QString nom = query.value(1).toString();
        projets.insert(id, nom);
    }

    return projets;
}
QSqlQueryModel* Clients::rechercherClients(const QString& filtre)
{


        QSqlQueryModel* model = new QSqlQueryModel();
        QString search = "%" + filtre.toUpper() + "%";  // on cherche n'importe où, insensible à la casse

        QSqlQuery query;
        query.prepare("SELECT * FROM CLIENTS WHERE "
                      "TO_CHAR(ID) LIKE :filtre OR "
                      "UPPER(NOM) LIKE :filtre OR "
                      "UPPER(PRENOM) LIKE :filtre OR "
                      "TO_CHAR(TEL) LIKE :filtre");

        query.bindValue(":filtre", search);
        query.exec();

        model->setQuery(query);
        return model;




}

// PDF

#include <QPdfWriter>
#include <QPainter>
#include <QPixmap>

bool Clients::genererPdfListeClients(const QString& cheminComplet)
{
    QPdfWriter pdf(cheminComplet);
    QPainter painter(&pdf);
    int i = 4000;

    painter.drawPixmap(QRect(100,100,2500,2500), QPixmap("C:/475929277_2284833118583698_1408526722633566348_n.png"));
    painter.drawText(800,2250,"MAQUETTE PLUS");
    painter.setPen(Qt::red);
    painter.setFont(QFont("Time New Roman", 25));
    painter.drawText(3000,1400,"Clients list");
    painter.setPen(Qt::black);
    painter.setFont(QFont("Time New Roman", 15));
    painter.drawRect(100,100,9400,2500);
    painter.drawRect(100,3000,9400,500);
    painter.setFont(QFont("Time New Roman", 9));
    painter.drawText(300,3300,"ID");
    painter.drawText(2000,3300,"Nom");
    painter.drawText(4000,3300,"Prenom");
    painter.drawText(5600,3300,"Email");
    painter.drawText(7000,3300,"DATE_CONTRAT");
    painter.drawText(8000,3300,"Tel");
    painter.drawRect(100,3000,9400,10700);

    QSqlQuery query("SELECT * FROM CLIENTS");
    while (query.next()) {
        painter.drawText(300, i, query.value(0).toString());
        painter.drawText(2000, i, query.value(1).toString());
        painter.drawText(4000, i, query.value(2).toString());
        painter.drawText(5600, i, query.value(3).toString());
        painter.drawText(7000, i, query.value(4).toString());
        painter.drawText(8000, i, query.value(5).toString());
        i += 500;
    }

    painter.end();
    return true;
}

//sms
QString Clients::getMessageDeRappel(int idClient)
{
    QSqlQuery qry;
    qry.prepare("SELECT DATE_CONTRAT FROM CLIENTS WHERE ID = :id");
    qry.bindValue(":id", idClient);

    if (qry.exec() && qry.next()) {
        QString date = qry.value(0).toString();
        return "Good morning, this is a reminder of your appointment on " + date;
    } else {
        qDebug() << "❌ Erreur récupération date pour ID" << idClient << ":" << qry.lastError().text();
        return QString();
    }
}



