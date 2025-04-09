#ifndef FOURNISSEURS_H
#define FOURNISSEURS_H

#include <QString>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlQueryModel>

class Fournisseurs
{
public:
    Fournisseurs();
    Fournisseurs(QString nom, QString adresse, QString email, int tel);

    int getId();
    void setNom(QString val);
    QString getNom();
    void setAdresse(QString val);
    QString getAdresse();
    void setEmail(QString val);
    QString getEmail();
    void setTel(int val);
    int getTel();

    // CRUD
    bool ajouter();
    bool modifier(int id, QString nom, QString adresse, QString email, int tel);
    bool supprimer(int id);
    QSqlQueryModel *afficher();

    // Tri
    QSqlQueryModel *trierParId();
    QSqlQueryModel *trierParNom();
    QSqlQueryModel *trierParPhone();

private:
    int id;
    QString nom;
    QString adresse;
    QString email;
    int tel;
};

#endif // FOURNISSEURS_H
