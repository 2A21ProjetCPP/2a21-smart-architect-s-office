#include "gclient.h"
#include "ui_gclient.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>

int id;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // affichage
    ui->tabc->setModel(c.afficher());
    // contrôle des entrées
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
    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    QDate selectedDate = ui->datec->date(); // Récupération de la date sélectionnée
    // Vérification que la date est future
    QDate today = QDate::currentDate();
    if (selectedDate <= today) {
        QMessageBox::warning(this, "Date invalide", "La date doit être supérieure à aujourd'hui !");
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
        ui->tabc->setModel(c.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("Ajout non effectué"), QMessageBox::Cancel);
    }
}
//update
void MainWindow::on_pushbutton_update_clicked()
{
    QString nom = ui->fnc->text().trimmed();
    QString prenom = ui->lnc->text().trimmed();
    QString email = ui->emailc->text().trimmed();
    int phone = ui->numeroc->text().toUInt();
    QString date = ui->datec->text().trimmed();

    if (nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || date.isEmpty() || phone == 0|| id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant de modifier.");
        return;
    }

    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    QDate selectedDate = ui->datec->date(); // Récupération de la date sélectionnée
    // Vérification que la date est future
    QDate today = QDate::currentDate();
    if (selectedDate <= today) {
        QMessageBox::warning(this, "Date invalide", "La date doit être supérieure à aujourd'hui !");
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
        ui->tabc->setModel(c.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("modification non effectué"), QMessageBox::Cancel);
    }
}
//delete
void MainWindow::on_pushbutton_delete_clicked()
{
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
            id=qry.value(0).toInt();
            ui->lnc->setText(qry.value(1).toString());
            ui->fnc->setText(qry.value(2).toString());
            ui->emailc->setText(qry.value(3).toString());
            ui->datec->setDate(qry.value(4).toDate());
            ui->numeroc->setText(qry.value(5).toString());
        }
    }
}
