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
    bool checkInFournisseur(int id, QString &nom, QString &time, QString &errorMsg);
    bool getFournisseurById(const QString &id, QString &nom, QString &adresse, QString &email, QString &tel, QString &errorMsg);
    bool exportListeFournisseursPDF(const QString &filePath, QString &errorMsg);
    QSqlQueryModel* rechercherFournisseurs(const QString &critere);
    QVariantMap getFournisseurParID(int id);


private:
    int id;
    QString nom;
    QString adresse;
    QString email;
    int tel;
};

#endif // FOURNISSEURS_H
