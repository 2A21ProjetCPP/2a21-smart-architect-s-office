#ifndef PROJETE_H
#define PROJETE_H

#include <QMainWindow>
#include <QPushButton>
#include <QTableWidget>
#include <QMessageBox>
#include <QStackedWidget>
#include <QSqlTableModel>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate> // Include QDate header

class Projet {
public:
    // Default constructor
    Projet();

    // Parameterized constructor
    Projet(int id, const QString &nom, const QDate &dateDebut, const QDate &dateFin, double budget, const QString &statut);

    // Method to add a project to the database
    bool ajouter();

    // Getter methods
    int getId() const;
    QString getNom() const;
    QDate getDateDebut() const;
    QDate getDateFin() const;
    double getBudget() const;
    QString getStatut() const;

    // Setter methods
    void setId(int id);
    void setNom(const QString &nom);
    void setDateDebut(const QDate &dateDebut);
    void setDateFin(const QDate &dateFin);
    void setBudget(double budget);
    void setStatut(const QString &statut);

private:
    int id;
    QString nom;
    QDate dateDebut;
    QDate dateFin;
    double budget;
    QString statut;
};

#endif // PROJETE_H
