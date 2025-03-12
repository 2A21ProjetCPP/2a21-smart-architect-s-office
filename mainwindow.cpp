#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>


int id ;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // affichage
    ui->tabf->setModel(f.afficher());
    // contrôle des entrées
    ui->numerof->setValidator(new QIntValidator(0, 999999, this));
    // Champs de texte
    QRegularExpression rx("[a-zA-Z]+");
    QValidator *validator = new QRegularExpressionValidator(rx, this);
    ui->namef->setValidator(validator);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ajouter
void MainWindow::on_push_Button_add_clicked()
{
    QString name = ui->namef->text().trimmed();
    QString adress = ui->adressef->text().trimmed();
    QString email = ui->mailf->text().trimmed();
    int phone = ui->numerof->text().toUInt();

    if (name.isEmpty() || adress.isEmpty() || email.isEmpty() || phone == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant d'ajouter.");
        return;
    }
    // Vérification du format de l'email
            QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    Fournisseurs f(name, adress, email, phone);
    bool test = f.ajouter();
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Fournisseur ajouté\nClick to cancel"), QMessageBox::Cancel);
        ui->namef->clear();
        ui->adressef->clear();
        ui->numerof->clear();
        ui->mailf->clear();
        ui->tabf->setModel(f.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"), QObject::tr("Ajout non effectué"), QMessageBox::Cancel);
    }
}

// supprimer
void MainWindow::on_pushButton_c_2_clicked()
{
    if (id == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez entrer un ID valide.");
        return;
    }

    bool test = f.supprimer(id);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Fournisseur supprimé\nClick to cancel"), QMessageBox::Cancel);
        ui->namef->clear();
        ui->adressef->clear();
        ui->numerof->clear();
        ui->mailf->clear();
        ui->tabf->setModel(f.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Suppression non effectuée"), QMessageBox::Cancel);
    }
}

// modifier
void MainWindow::on_pushButton_c_clicked()
{
    QString name = ui->namef->text().trimmed();
    QString adress = ui->adressef->text().trimmed();
    QString email = ui->mailf->text().trimmed();
    int phone = ui->numerof->text().toUInt();

    if (id == 0 || name.isEmpty() || adress.isEmpty() || email.isEmpty() || phone == 0) {
        QMessageBox::warning(this, "Champ vide", "Veuillez remplir tous les champs avant de modifier.");
        return;
    }
    // Vérification du format de l'email
    QRegularExpression emailFormat(R"(^[a-zA-Z0-9._%+-]+@[a-zA-Z0-9.-]+\.[a-zA-Z]{2,}$)");
    if (!emailFormat.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Veuillez entrer une adresse email valide !");
        return;
    }
    bool test = f.modifier(id, name, adress, email, phone);
    if (test) {
        QMessageBox::information(nullptr, QObject::tr("ok"),
                                 QObject::tr("Modifié\nClick to cancel"), QMessageBox::Cancel);
        ui->namef->clear();
        ui->adressef->clear();
        ui->numerof->clear();
        ui->mailf->clear();
        ui->tabf->setModel(f.afficher());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Modification non effectuée"), QMessageBox::Cancel);
    }
}

// remplissage auto
void MainWindow::on_tabf_activated(const QModelIndex &index)
{
    QString val = ui->tabf->model()->data(index).toString();
    QSqlQuery qry;
    qry.prepare("SELECT * FROM fournisseurs WHERE id =" + val );

    if (qry.exec()) {
        while (qry.next()) {
            id=(qry.value(0).toInt());
            ui->namef->setText(qry.value(1).toString());
            ui->adressef->setText(qry.value(2).toString());
            ui->mailf->setText(qry.value(3).toString());
            ui->numerof->setText(qry.value(4).toString());
        }
    }
}

void MainWindow::on_pushButton_16_clicked()
{
    ui->stackedWidget_2->setCurrentIndex(1);
}


void MainWindow::on_pushButton_17_clicked()
{
    ui->stackedWidget_2->setCurrentIndex(0);
}

