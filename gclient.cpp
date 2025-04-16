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

int id;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    // affichage
    ui->tableView->setModel(c.avoir());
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
        ui->tableView->setModel(c.avoir());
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
// trie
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

// chercher
void MainWindow::on_lineEdit_6_textChanged(const QString &arg1)
{
    QSqlQueryModel *model= new QSqlQueryModel();
    QSqlQuery   *query= new QSqlQuery();
    query->prepare("SELECT * FROM CLIENTS WHERE ID  LIKE'"+arg1+"%' or NOM  LIKE'"+arg1+"%' or PRENOM  LIKE'"+arg1+"%' or TEL LIKE'"+arg1+"%'");
    query->exec();
    if (query->next()) {
        model->setQuery(*query);
        ui->tabc->setModel(model);
    }
    else {
        QMessageBox::critical(nullptr, QObject::tr("SEARCH"),
                              QObject::tr("NO MATCH FOUND !!\n"
                                          "Click Cancel to exit."), QMessageBox::Cancel);
        ui->lineEdit_6->clear();}
}
// PDF
void MainWindow::on_pushButton_10_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Open Directory"),
                                                    "/home",
                                                    QFileDialog::ShowDirsOnly
                                                        | QFileDialog::DontResolveSymlinks);
    qDebug()<<dir;
    QPdfWriter pdf(dir+"/PdfList.pdf");
    QPainter painter(&pdf);
    int i = 4000;

    painter.drawPixmap(QRect(100,100,2500,2500),QPixmap("C:/475929277_2284833118583698_1408526722633566348_n.png"));
    painter.drawText(800,2250,"MAQUETTE PLUS");
    painter.setPen(Qt::red);
    painter.setFont(QFont("Time New Roman", 25));
    painter.drawText(3000,1400,"Clients list");
    painter.setPen(Qt::black);
    painter.setFont(QFont("Time New Roman", 15));
    painter.drawRect(100,100,9400,2500); // dimension taa rectangle li fih liste
    painter.drawRect(100,3000,9400,500);
    painter.setFont(QFont("Time New Roman", 9));
    painter.drawText(300,3300,"ID");
    painter.drawText(2000,3300,"Nom");
    painter.drawText(4000,3300,"Prenom");
    painter.drawText(5600,3300,"Email");
    painter.drawText(7000,3300,"DATE_CONTRAT");
    painter.drawText(8000,3300,"Tel");
    painter.drawRect(100,3000,9400,10700);
    QTextDocument previewDoc;
    QString pdflist = QDate::currentDate().toString("'data_'MM_dd_yyyy'.txt'");
    QTextCursor cursor(&previewDoc);
    QSqlQuery query;
    query.prepare("select * from clients");
    query.exec();
    while (query.next())
    {
        painter.drawText(300,i,query.value(0).toString());
        painter.drawText(2000,i,query.value(1).toString());
        painter.drawText(4000,i,query.value(2).toString());
        painter.drawText(5600,i,query.value(3).toString());
        painter.drawText(7000,i,query.value(4).toString());
        painter.drawText(8000,i,query.value(5).toString());
        i = i +500;
    }
    int reponse = QMessageBox::question(this, "Générer PDF", "<PDF Enregistré>...Vous Voulez Affichez Le PDF ?",
                                        QMessageBox::Yes|QMessageBox::No);
    if (reponse == QMessageBox::Yes)
    {
        QDesktopServices::openUrl(QUrl::fromLocalFile(dir+"/PdfList.pdf"));

        painter.end();
    }
    else
    {
        painter.end();
    }

}
// stats
void MainWindow::on_STAT_clicked()
{
    // Étape 1 : Récupérer les données de DATE_CONTRAT depuis la base
    QSqlQueryModel *model = new QSqlQueryModel();
    model->setQuery("SELECT DATE_CONTRAT FROM CLIENTS");

    QMap<int, int> rendezvousByMonth;

    while (model->canFetchMore()) {
        model->fetchMore();
    }

    for (int i = 0; i < model->rowCount(); ++i) {
        QString dateStr = model->data(model->index(i, 0)).toString();
        QDate date = QDate::fromString(dateStr, "dd/MM/yyyy");  // ✅ Format corrigé

        if (date.isValid()) {
            int month = date.month();
            rendezvousByMonth[month]++;
        } else {
            qDebug() << "Invalid date format:" << dateStr;
        }
    }

    // Étape 2 : Préparer les données pour le graphique
    QStringList months = {"January", "February", "March", "April", "May", "June",
                          "July", "August", "September", "October", "November", "December"};

    QList<int> rendezvousCounts(12, 0);

    for (int month = 1; month <= 12; ++month) {
        rendezvousCounts[month - 1] = rendezvousByMonth.value(month, 0);
    }

    // Étape 3 : Créer le graphique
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

    // Étape 4 : Définir les axes
    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(months);
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Nombre de contrats");
    axisY->setLabelFormat("%i");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    // Étape 5 : Affichage
    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->resize(1000, 500);
    chartView->show();
}
// notification sms
void MainWindow::on_pushButton_TRI1_2_clicked()
{

    QSqlQuery qry;
    qry.prepare("SELECT DATE_CONTRAT FROM clients WHERE id = :id");
    qry.bindValue(":id", id);

    if (qry.exec()) {
        while (qry.next()) {
            QString date =qry.value(0).toString();
            QString msg = "Good morning this is a reminder of your appointement of "+ date;
            sender.sendSms("+21697967146",msg );
        }
    }
}

