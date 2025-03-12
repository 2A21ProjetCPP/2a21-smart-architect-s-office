#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // affichage
    ui->tabc->setModel(c.afficher());
    // contrôle des entrées
    ui->idc->setValidator(new QIntValidator(0, 999999, this));
    ui->numeroc->setValidator(new QIntValidator(0, 999999, this));
    // Champs de texte
    QRegularExpression rx("[a-zA-Z]+");
    QValidator *validator = new QRegularExpressionValidator(rx, this);
    ui->fnc->setValidator(validator);
    ui->lnc->setValidator(validator);
}


MainWindow::~MainWindow()
{
    delete ui;
}

//ajouter
void MainWindow::on_ajouter_clicked()
{
    QString nom = ui->fnc->text().trimmed();
    QString prenom = ui->lnc->text().trimmed();
    QString email = ui->emailc->text().trimmed();
    int phone = ui->numeroc->text().toUInt();
    QString date = ui->datec->text().trimmed();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || date.isEmpty() || phone == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant d'ajouter.");
        return;
    }

    Clients f(nom,prenom, email, phone,date);
    bool test = f.ajouter();
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Clients ajouté\nClick to cancel"), QMessageBox::Cancel);
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->idc->clear();
        ui->tabc->setModel(c.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("Ajout non effectué"), QMessageBox::Cancel);
    }
}
//update
void MainWindow::on_pushbutton_CANCEL_clicked()
{
    int id = ui->idc->text().toUInt();
    QString nom = ui->fnc->text().trimmed();
    QString prenom = ui->lnc->text().trimmed();
    QString email = ui->emailc->text().trimmed();
    int phone = ui->numeroc->text().toUInt();
    QString date = ui->datec->text().trimmed();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || date.isEmpty() || phone == 0|| id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant de modifier.");
        return;
    }


    bool test = c.modifier(id,nom,prenom, email, phone,date);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Clients modifié\nClick to cancel"), QMessageBox::Cancel);
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->idc->clear();
        ui->tabc->setModel(c.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("modification non effectué"), QMessageBox::Cancel);
    }
}
//delete
void MainWindow::on_pushbutton_CANCEL_2_clicked()
{
    int id = ui->idc->text().toUInt();
    if (id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez entrer un ID valide.");
        return;
    }

    bool test = c.supprimer(id);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("CLient supprimé\nClick to cancel"), QMessageBox::Cancel);
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->idc->clear();
        ui->tabc->setModel(c.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Suppression non effectuée"), QMessageBox::Cancel);
    }
}
// remplissage
void MainWindow::on_tabc_activated(const QModelIndex &index)
{
    QString val = ui->tabc->model()->data(index).toString();
    QSqlQuery qry;
    qry.prepare("SELECT * FROM clients WHERE id=" + val);

    if (qry.exec()) {
        while (qry.next()) {
            ui->idc->setText(qry.value(0).toString());
            ui->lnc->setText(qry.value(1).toString());
            ui->fnc->setText(qry.value(2).toString());
            ui->emailc->setText(qry.value(3).toString());
            ui->datec->setDate(qry.value(4).toDate());
            ui->numeroc->setText(qry.value(5).toString());
        }
    }
}
