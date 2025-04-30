#ifndef CLIENTS_H
#define CLIENTS_H

#include <QString>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlQueryModel>


#include <QObject>
#include <QString>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QUrlQuery>
#include <QByteArray>
#include <QMap>




class Clients {
public:
    Clients();
    Clients(QString, QString, QString, int, QString);

    int getId();
    void setNom(QString val);
    QString getNom();
    void setPrenom(QString val);
    QString getPrenom();
    void setEmail(QString val);
    QString getEmail();
    void setDateContrat(QString val);
    QString getDateContrat();
    void setTel(int val);
    int getTel();

    // CRUD Operations
    bool ajouter();
    bool modifier(int, QString, QString, QString, int, QString);
    bool supprimer(int);
    QSqlQueryModel* afficher();
    QSqlQueryModel* avoir();
    // Sorting Methods
    QSqlQueryModel* trieId();
    QSqlQueryModel* trieFirst();
    QSqlQueryModel* trieLast();
    QStringList verifierQuantiteZero();
    QMap<int, int> statistiquesContratsParMois();
    bool recupererClientParId(int id, QString &nom, QString &prenom, QString &email, QString &dateContrat, QString &tel);
    bool ajouterAvecProjet(int idProjet); // ajoute le client + l'association
    QMap<int, QString> recupererListeProjets(); // ID -> nom
    QSqlQueryModel* rechercherClients(const QString& filtre);
    bool genererPdfListeClients(const QString& cheminComplet);
    QString getMessageDeRappel(int idClient);


private:
    int id;
    QString nom;
    QString prenom;
    QString email;
    QString dateContrat;
    int tel;
};







#endif // CLIENTS_H
