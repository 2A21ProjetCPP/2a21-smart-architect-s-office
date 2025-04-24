#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlTableModel>
#include <QByteArray>
#include <QPixmap>
#include <QPdfWriter>
#include <QPainter>
#include <QSqlRecord>
#include <QMessageBox>
#include <QFileDialog>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
//#include <opencv2/opencv.hpp>
#include <QElapsedTimer>
#include <QCoreApplication>
#include <QMessageBox>


class Employee
{

    QString id,nom, prenom, email, poste, salaire, mdp, tel, question, reponse;
    QByteArray image;

public:
    Employee(QString,QString, QString, QString, QString, QString, QString, QString, QByteArray image, QString, QString);


    QString getid(){return id;}
    QString getNom(){return nom;}
    QString getPrenom(){return prenom;}
    QString getEmail(){return email;}
    QString getposte(){return poste;}
    QString getSalaire(){return salaire;}
    QString getMdp(){return mdp;}
    QString getTel(){return tel;}
    QString getQuestion(){return question;}
    QString getReponse(){return reponse;}
    QByteArray getImage(){return image;}
    void setId(QString n){id=n;}
    void setNom(QString n){nom=n;}
    void setPrenom(QString n){prenom=n;}
    void setEmail(QString n){email=n;}
    void setPoste(QString n){poste=n;}
    void setSalaire(QString n){salaire=n;}
    void setMdp(QString n){mdp=n;}
    void setTel(QString n){tel=n;}
    void setImage(QByteArray image);
    void setQuestion(QString question);
    void setReponse(QString reponse);

    QString matchedEmail;
    bool ajouter();
    QSqlTableModel   * afficher();
    QSqlTableModel   * sort(bool ascending);
    bool supprimer(QString n);
    QSqlTableModel* search(const QString &text);
    void pdf();
    QChartView* createPieChart();
    bool login(QString email, QString password);
    QString role(const QString& email);
    QString getSecurityQuestion(QString email);
    QString getSecurityAnswer(QString email);
    bool faceLogin(QWidget *parent = nullptr);
    bool resetPassword(QString email, QString newPassword);

};

#endif // EMPLOYEE_H
