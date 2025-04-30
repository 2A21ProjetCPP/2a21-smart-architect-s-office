#ifndef PROJET_H
#define PROJET_H

#include <QString>
#include <QDate>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>
#include <QTableWidgetItem>
#include "ui_projet.h" // Include the generated UI header
#include <string>
#include<QSql>

class Projet
{
public:
    // Constructors
    Projet();

    int selectedRow=-1;
    int getID();
    QString getNom();
    QDate getDateDebut();
    QDate getDateFin();
    double getBudget();
    std::string getStatut();
    void setID(int x);
    void setNom(QString x);
    void setDateDebut(QDate x);
    void setDateFin(QDate x);
    void setStatut(std::string x);
    void setBudget(double x);
    bool supprimer(QString ID);
    void ajout(Ui::projet *ui);
    void afficher(Ui::projet *ui);
    void tri(Ui::projet *ui);
    void search(Ui::projet *ui);
    bool update(QString newBudget,QString newDateFin,QString newNom , QString newDateDebut , QString newStatut , QString id);
    private:
        int ID;
        QString nom;
        QDate dateDebut;
        QDate dateFin;
        double budget;
        std::string statut;

    };

#endif // RESSOURCE_H



