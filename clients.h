#ifndef CLIENTS_H
#define CLIENTS_H

#include <QString>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlQueryModel>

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

private:
    int id;
    QString nom;
    QString prenom;
    QString email;
    QString dateContrat;
    int tel;
};

#endif // CLIENTS_H
