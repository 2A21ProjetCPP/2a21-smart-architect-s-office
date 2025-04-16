#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>
#include <QMessageBox>
#include<QSystemTrayIcon>
#include <QFileDialog>
#include <QPainter>
#include <QDate>
#include <QPdfWriter>
#include <QDesktopServices>
#include <QUrl>
#include <QPixmap>
#include <QTextToSpeech>
#include "qrcode.h"

using namespace qrcodegen;
using namespace std;

int id ;
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
  // affichage des fournisseurs dans le tableau
    ui->tabf->setModel(f.afficher());
    // contrôle des entrées
    ui->numerof->setValidator(new QIntValidator(0, 99999999, this));
    // Champs de texte
    QRegularExpression rx("[a-zA-Z]+");
    QValidator *validator = new QRegularExpressionValidator(rx, this);
    ui->namef->setValidator(validator);
}

MainWindow::~MainWindow()
{
    delete ui;//liberer la memoire allouee a linterface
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
// trie
void MainWindow::on_comboBox_currentIndexChanged(int index)
{
    if (index == 0) {
        ui->tabf->setModel(f.trierParId());
    }
    if (index == 1) {
        ui->tabf->setModel(f.trierParNom());
    }
    if (index == 2) {
        ui->tabf->setModel(f.trierParPhone());
    }
}
// recherche
void MainWindow::on_lineEdit_8_textChanged(const QString &arg1)
{
    QSqlQueryModel *model= new QSqlQueryModel();
    QSqlQuery   *query= new QSqlQuery();
    query->prepare("SELECT * FROM FOURNISSEURS WHERE ID  LIKE'"+arg1+"%' or NOM  LIKE'"+arg1+"%' or EMAIL  LIKE'"+arg1+"%' or TEL LIKE'"+arg1+"%'");
    query->exec();
    if (query->next()) {
        model->setQuery(*query);
        ui->tabf->setModel(model);
    }
    else {
        QMessageBox::critical(nullptr, QObject::tr("SEARCH"),
                              QObject::tr("NO MATCH FOUND !!\n"
                                          "Click Cancel to exit."), QMessageBox::Cancel);
        ui->lineEdit_8->clear();}
}
// ¨PDF
void MainWindow::on_push_Button_add_2_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Open Directory"),
                                                    "/home",
                                                    QFileDialog::ShowDirsOnly
                                                        | QFileDialog::DontResolveSymlinks);
    qDebug()<<dir;
    QPdfWriter pdf(dir+"/PdfList.pdf");
    QPainter painter(&pdf);
    int i = 4000;

    painter.drawPixmap(QRect(100,100,2500,2500),QPixmap("C:/maquette.png"));
    painter.drawText(900,650,"MAQUETTE PLUS");
    painter.setPen(Qt::red);
    painter.setFont(QFont("Time New Roman", 25));
    painter.drawText(3000,1400,"Fournissuer list");
    painter.setPen(Qt::black);
    painter.setFont(QFont("Time New Roman", 15));
    painter.drawRect(100,100,9400,2500); //
    painter.drawRect(100,3000,9400,500);
    painter.setFont(QFont("Time New Roman", 9));
    painter.drawText(300,3300,"ID");
    painter.drawText(2000,3300,"Nom");
    painter.drawText(4000,3300,"ADRESSE");
    painter.drawText(5600,3300,"EMAIL");
    painter.drawText(7000,3300,"Tel");
    painter.drawRect(100,3000,9400,10700);
    QTextDocument previewDoc;
    QString pdflist = QDate::currentDate().toString("'data_'MM_dd_yyyy'.txt'");
    QTextCursor cursor(&previewDoc);
    QSqlQuery query;
    query.prepare("select * from FOURNISSEURS");
    query.exec();
    while (query.next())
    {
        painter.drawText(300,i,query.value(0).toString());
        painter.drawText(2000,i,query.value(1).toString());
        painter.drawText(4000,i,query.value(2).toString());
        painter.drawText(5600,i,query.value(3).toString());
        painter.drawText(7000,i,query.value(4).toString());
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
// qr code
void MainWindow::on_push_Button_add_3_clicked()
{
    int tabeq=ui->tabf->currentIndex().row();
    QVariant idd=ui->tabf->model()->data(ui->tabf->model()->index(tabeq,0));
    QString id=idd.toString();
    // QString code=idd.toSTring();
    QSqlQuery qry;
    qry.prepare("select * from FOURNISSEURS where ID=:code");
    qry.bindValue(":code",id);
    qry.exec();

    QString nom,adresse,email,tel;//attributs

    while(qry.next()){

        id=qry.value(0).toString();
        nom=qry.value(1).toString();
        adresse=qry.value(2).toString();
        email=qry.value(3).toString();
        tel=qry.value(4).toString();
    }
    id=QString(id);
    id="CODE:\t" +id+ "NOM\t:" +nom+ "adresse:\t" +adresse+ "email:\t" +email+ "tel:\t" +tel;
    QrCode qr = QrCode::encodeText(id.toUtf8().constData(), QrCode::Ecc::HIGH);

    // Read the black & white pixels
    QImage im(qr.getSize(),qr.getSize(), QImage::Format_RGB888);
    for (int y = 0; y < qr.getSize(); y++) {
        for (int x = 0; x < qr.getSize(); x++) {
            int color = qr.getModule(x, y);  // 0 for white, 1 for black

            // You need to modify this part
            if(color==0)
                im.setPixel(x, y,qRgb(254, 254, 254));
            else
                im.setPixel(x, y,qRgb(0, 0, 0));
        }
    }
    im=im.scaled(200,200);
    ui->qr->setPixmap(QPixmap::fromImage(im));
}
// text to speech
void MainWindow::on_push_Button_add_4_clicked()
{
    QTextToSpeech *speech = new QTextToSpeech(this);
    speech->setLocale(QLocale::English);
    speech->setVoice(speech->availableVoices().first());
    speech->say("Hello everyone , " + ui->namef->text() + "is required in administration");
}

