#include "gfournisseur.h"
#include "ui_gfournisseur.h"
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
#include <QDateTime>
#include "qrcode.h"
#include <QSqlQuery>
#include <QSqlError>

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
    A.connect_arduino();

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
    int idInt = val.toInt();

    Fournisseurs f;
    QVariantMap fournisseur = f.getFournisseurParID(idInt);

    if (!fournisseur.isEmpty()) {
        id = fournisseur["id"].toInt();
        ui->namef->setText(fournisseur["nom"].toString());
        ui->adressef->setText(fournisseur["adresse"].toString());
        ui->mailf->setText(fournisseur["email"].toString());
        ui->numerof->setText(fournisseur["tel"].toString());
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
    Fournisseurs f;
    QSqlQueryModel* model = f.rechercherFournisseurs(arg1);

    if (model) {
        ui->tabf->setModel(model);
    } else {
        QMessageBox::critical(this, "Recherche", "Aucun résultat trouvé.");
        ui->lineEdit_8->clear();
    }
}

// ¨PDF
void MainWindow::on_push_Button_add_2_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, tr("Choisir un dossier"),
                                                    "/home",
                                                    QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks);
    if (dir.isEmpty())
        return;

    QString filePath = dir + "/PdfList.pdf";
    Fournisseurs fournisseur;
    QString errorMsg;

    if (!fournisseur.exportListeFournisseursPDF(filePath, errorMsg)) {
        QMessageBox::critical(this, "Erreur PDF", "Échec lors de la génération du PDF :\n" + errorMsg);
        return;
    }

    int reponse = QMessageBox::question(this, "Générer PDF", "<PDF enregistré>... Voulez-vous l'afficher ?",
                                        QMessageBox::Yes | QMessageBox::No);
    if (reponse == QMessageBox::Yes) {
        QDesktopServices::openUrl(QUrl::fromLocalFile(filePath));
    }
}

// qr code
void MainWindow::on_push_Button_add_3_clicked()
{
    int tabeq = ui->tabf->currentIndex().row();
    if (tabeq < 0) {
        QMessageBox::warning(this, "QR Code", "Veuillez sélectionner un fournisseur dans le tableau.");
        return;
    }

    QVariant idd = ui->tabf->model()->data(ui->tabf->model()->index(tabeq, 0));
    QString id = idd.toString();

    Fournisseurs fournisseur;
    QString nom, adresse, email, tel, errorMsg;

    if (!fournisseur.getFournisseurById(id, nom, adresse, email, tel, errorMsg)) {
        QMessageBox::critical(this, "Erreur", errorMsg);
        return;
    }

    QString qrText = "CODE:\t" + id +
                     "\nNOM:\t" + nom +
                     "\nadresse:\t" + adresse +
                     "\nemail:\t" + email +
                     "\ntel:\t" + tel;

    QrCode qr = QrCode::encodeText(qrText.toUtf8().constData(), QrCode::Ecc::HIGH);

    QImage im(qr.getSize(), qr.getSize(), QImage::Format_RGB888);
    for (int y = 0; y < qr.getSize(); y++) {
        for (int x = 0; x < qr.getSize(); x++) {
            int color = qr.getModule(x, y);
            im.setPixel(x, y, color == 0 ? qRgb(254, 254, 254) : qRgb(0, 0, 0));
        }
    }

    im = im.scaled(150, 150);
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




// ------------------------------------------------------------- ARDUINO ----------------------------------------------------------------//


void MainWindow::on_searchAndDisplayOnLCDButton_clicked()
{
    QString idText = ui->lineEdit_search_LCD->text();
    int id = idText.toInt();

    Fournisseurs fournisseur;
    QString nom, time, errorMsg;

    if (fournisseur.checkInFournisseur(id, nom, time, errorMsg)) {
        // Tout s'est bien passé
        QString fullMessage = nom + " est arrive\n" + time;
        A.write_to_arduino(fullMessage.toUtf8() + "\n");
        qDebug() << "Check-in réussi pour" << nom;
    } else {
        // Erreur ou fournisseur introuvable
        QString message = "Erreur : " + errorMsg;
        A.write_to_arduino(message.toUtf8() + "\n");
        QMessageBox::warning(this, "Erreur", errorMsg);
        qDebug() << "Échec du check-in :" << errorMsg;
    }
}
