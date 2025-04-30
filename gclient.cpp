#include "gclient.h"
#include "ui_gclient.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>
#include <QFileDialog>
#include <QPainter>
#include <QDate>
#include <QPdfWriter>
#include <QDesktopServices>
#include <QUrl>
#include <QPixmap>
#include <QSqlQueryModel>
#include <QSqlRecord>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QChart>
#include <QChartView>
#include <QPainter>
#include <QPen>
#include <QDebug>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QSqlError>
#include <QDate>
#include <QMap>
#include <QStringList>
#include <QDebug>
#include <QtCharts/QChart>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include "smssender.h"
#include "arduino.h"

int id;
 SmsSender sender;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // affichage
    ui->tableView->setModel(c.avoir());
    ui->tabc->setModel(c.afficher());

    // 🔽 Appel de la méthode pour remplir la comboBox des projets
    chargerListeProjets();

    // contrôle des entrées
    ui->numeroc->setValidator(new QIntValidator(0, 999999, this));
    // Champs de texte
    QRegularExpression rx("[a-zA-Z]+");
    QValidator *validator = new QRegularExpressionValidator(rx, this);
    ui->fnc->setValidator(validator);
    ui->lnc->setValidator(validator);
    connect(ui->pushButton_11, &QPushButton::clicked, this , &MainWindow::on_pushButton_verifRessources_clicked);
    int ret=A.connect_arduino(); // lancer la connexion à arduino
    switch(ret){
    case(0):qDebug()<< "arduino is available and connected to : "<< A.getarduino_port_name();
        break;
    case(1):qDebug() << "arduino is available but not connected to :" <<A.getarduino_port_name();
        break;
    case(-1):qDebug() << "arduino is not available";
    }
    QObject::connect(A.getserial(),SIGNAL(readyRead()),this,SLOT(verifierEtAfficherRessourcesEpuisees())); // permet de lancer
    //le slot update_label suite à la reception du signal readyRead (reception des données).

}
//done
void MainWindow::chargerListeProjets()
{
    QMap<int, QString> projets = c.recupererListeProjets();

    for (auto it = projets.begin(); it != projets.end(); ++it) {
        ui->chargerListeProjets->addItem(it.value(), it.key());
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

//ajouter done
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

    // Vérification que la date est future
    QDate selectedDate = ui->datec->date();
    QDate today = QDate::currentDate();
    if (selectedDate <= today) {
        QMessageBox::warning(this, "Date invalide", "La date doit être supérieure à aujourd'hui !");
        return;
    }

    if (ui->chargerListeProjets->currentIndex() == -1) {
        QMessageBox::warning(this, "Projet manquant", "Veuillez sélectionner un projet !");
        return;
    }

    int idProjet = ui->chargerListeProjets->currentData().toInt();
    Clients f(nom, prenom, email, phone, date);
    bool test = f.ajouterAvecProjet(idProjet);

    if (test) {
        QMessageBox::information(this, "Succès", "Client et projet ajoutés avec succès !");
        ui->fnc->clear();
        ui->lnc->clear();
        ui->emailc->clear();
        ui->datec->clear();
        ui->numeroc->clear();
        ui->chargerListeProjets->setCurrentIndex(0);
        ui->tabc->setModel(c.afficher());
        ui->tableView->setModel(c.avoir());
    } else {
        QMessageBox::critical(this, "Erreur", "Ajout du client ou association au projet échouée.");
    }
}

//update done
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
//delete done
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
        ui->tableView->setModel(c.avoir());
    } else {
        QMessageBox::critical(nullptr, QObject::tr("not ok"),
                              QObject::tr("Suppression non effectuée"), QMessageBox::Cancel);
    }
}
// remplissage done
void MainWindow::on_tabc_activated(const QModelIndex &index)
{


        QString val = ui->tabc->model()->data(index).toString();
        id = val.toInt();

        QString nom, prenom, email, dateContrat, tel;

        if (c.recupererClientParId(id, nom, prenom, email, dateContrat, tel)) {
            ui->lnc->setText(nom);
            ui->fnc->setText(prenom);
            ui->emailc->setText(email);
            ui->datec->setDate(QDate::fromString(dateContrat, "dd/MM/yyyy")); // adapte si nécessaire
            ui->numeroc->setText(tel);
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de récupérer les données du client.");
        }
}



// trie done
void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    if(index==0){
        ui->tabc->setModel(c.trieFirst());
    }
    if(index==1){
        ui->tabc->setModel(c.trieLast());
    }
    if(index==2){
        ui->tabc->setModel(c.trieId());
    }
}

// chercher done
void MainWindow::on_lineEdit_6_textChanged(const QString &arg1)
{
    QSqlQueryModel* model = c.rechercherClients(arg1);

    if (model->rowCount() > 0) {
        ui->tabc->setModel(model);
    } else {
        QMessageBox::critical(this, "Recherche", "Aucun résultat trouvé !");
        ui->lineEdit_6->clear();
    }
}


// PDF done
void MainWindow::on_pushButton_10_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Choisir un dossier"), "/home", QFileDialog::ShowDirsOnly);
    if (dir.isEmpty())
        return;

    QString fichierPdf = dir + "/PdfList.pdf";
    if (c.genererPdfListeClients(fichierPdf)) {
        int reponse = QMessageBox::question(this, "Générer PDF", "PDF enregistré ! Voulez-vous l’ouvrir ?",
                                            QMessageBox::Yes | QMessageBox::No);
        if (reponse == QMessageBox::Yes) {
            QDesktopServices::openUrl(QUrl::fromLocalFile(fichierPdf));
        }
    } else {
        QMessageBox::critical(this, "Erreur", "Échec de la génération du PDF.");
    }
}

// stats done
void MainWindow::on_STAT_clicked()
{
    QMap<int, int> data = c.statistiquesContratsParMois();

    QStringList months = {"January", "February", "March", "April", "May", "June",
                          "July", "August", "September", "October", "November", "December"};

    QList<int> rendezvousCounts(12, 0);
    for (int month = 1; month <= 12; ++month) {
        rendezvousCounts[month - 1] = data.value(month, 0);
    }

    QBarSet *set = new QBarSet("DATE_CONTRAT");
    for (int count : rendezvousCounts) {
        *set << count;
    }

    QBarSeries *series = new QBarSeries();
    series->append(set);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Nombre de contrats par mois");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(months);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Nombre de contrats");
    axisY->setLabelFormat("%i");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->resize(1000, 500);
    chartView->show();
}

// notification sms
void MainWindow::on_pushButton_TRI1_2_clicked()
{
    QString message = c.getMessageDeRappel(id); // `id` est l'ID du client sélectionné

    if (!message.isEmpty()) {
        sender.sendSms("+21697967146", message);
         // Ou utiliser SmsSender si tu préfères
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible de générer le message.");
    }
}

#include <QMessageBox>
#include "clients.h"

void MainWindow::verifierEtAfficherRessourcesEpuisees()
{
    Clients c;
    QStringList ids = c.verifierQuantiteZero();

    if (!ids.isEmpty()) {
        QString message = "Les ressources suivantes ont une quantité nulle :\n";
        for (const QString& id : ids) {
            message += "• ID " + id + "\n";
        }

        // 🔴 Envoyer "1" à Arduino (buzzer ON)
        A.write_to_arduino("1");

        QMessageBox::warning(this, "Quantité épuisée", message);
    } else {
        qDebug() << "✅ Toutes les ressources ont une quantité > 0.";

        // 🟢 Envoyer "0" à Arduino (buzzer OFF)
        A.write_to_arduino("0");
    }
}
void MainWindow::on_pushButton_verifRessources_clicked()
{
    verifierEtAfficherRessourcesEpuisees();
}


