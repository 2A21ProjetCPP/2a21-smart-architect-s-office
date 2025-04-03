#include "gemployee.h"
#include "./ui_gemployee.h"
#include <QSqlRecord>
#include <QRegularExpression>
#include <QtCharts/QChartView>
#include <QGraphicsDropShadowEffect>


Gemployee::Gemployee(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Gemployee), em("", "", "", "", "", "", "", "",imageData)
{

    ui->setupUi(this);

    QSqlTableModel *model = em.afficher();

    ui->employeeList->setModel(model);
    ui->employeeList->hideColumn(model->fieldIndex("mdp"));
    ui->employeeList->hideColumn(model->fieldIndex("image"));

    ui->employeeList->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->employeeList->resizeColumnsToContents();

    ui->employeeList->horizontalHeader()->setStretchLastSection(true);
    ui->employeeList->verticalHeader()->setVisible(false);

    connect(ui->employeeList, &QTableView::doubleClicked, this, &Gemployee::onRowDoubleClicked);
    connect(ui->leSearch, &QLineEdit::textChanged, this, &Gemployee::search);

    QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(50);
    shadow->setOffset(0, 15);
    shadow->setColor(QColor(0, 0, 0, 40));
    ui->widget_8->setGraphicsEffect(shadow);

    ui->emailIcon->setParent(ui->leEmail_2);
    ui->mdpIcon->setParent(ui->leMdp);
    int iconX = 6;
    int iconSize = 20;
    int iconY = (ui->leEmail_2->height() - iconSize) / 2;
    ui->emailIcon->move(iconX, iconY);
    ui->mdpIcon->move(iconX, iconY);




}

Gemployee::~Gemployee()
{
    delete ui;
}

void Gemployee::on_confirmButton_3_clicked()
{
    QString id = ui->leCin->text();
    QString nom = ui->leNom->text();
    QString prenom = ui->lePrenom->text();
    QString email = ui->leEmail->text();
    QString poste = ui->leRole->text();
    QString salaire = ui->leSalaire->text();
    QString tel = ui->leTel->text();
    QString mdp = ui->leCin->text();
    static QRegularExpression nomReg("^[A-Za-z]+$");
    static QRegularExpression emailReg(R"(^[\w.-]+@[\w.-]+\.[a-zA-Z]{2,4}$)");
    static QRegularExpression numReg(R"(^\d+$)");

    if (id.isEmpty() || nom.isEmpty() || prenom.isEmpty() || email.isEmpty() || poste.isEmpty() ||
        salaire.isEmpty() || tel.isEmpty() || mdp.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Tous les champs doivent être remplis.");
        return;
    }
    if (!numReg.match(id).hasMatch() || id.length() != 8) {
        QMessageBox::warning(this, "Erreur", "Le cin ne doit contenir que 8 chiffres.");
        return;
    }
    if (!numReg.match(tel).hasMatch() || tel.length() != 8) {
        QMessageBox::warning(this, "Erreur", "Le tel ne doit contenir que 8 chiffres.");
        return;
    }
    if (!numReg.match(salaire).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Le salaire ne doit contenir que des chiffres.");
        return;
    }
    if (!nomReg.match(nom).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Le nom ne doit contenir que des lettres.");
        return;
    }

    if (!nomReg.match(prenom).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Le prenom ne doit contenir que des lettres.");
        return;
    }
    if (!emailReg.match(email).hasMatch()) {
        QMessageBox::warning(this, "Erreur", "Email invalide.");
        return;
    }

    Employee e(id, nom, prenom, email, poste, salaire, mdp, tel, imageData);

    if (e.ajouter()) {
        QMessageBox::information(this, "Success", "Employee ajoute");

        ui->leCin->clear();
        ui->leNom->clear();
        ui->lePrenom->clear();
        ui->leEmail->clear();
        ui->leRole->clear();
        ui->leSalaire->clear();
        ui->leTel->clear();
        ui->img->clear();
        imageData.clear();


        QSqlTableModel *model = em.afficher();
        if (model) {
            ui->employeeList->setModel(model);
            ui->employeeList->hideColumn(model->fieldIndex("mdp"));
            ui->employeeList->hideColumn(model->fieldIndex("image"));
        }

    } else {
        QMessageBox::warning(this, "Erreur", "Failed to add employee.");
    }
}

void Gemployee::onRowDoubleClicked(const QModelIndex &index){
    if (index.column() != 0) {
        return;
    }
    int row = index.row();
    QString id = ui->employeeList->model()->data(ui->employeeList->model()->index(row, 0)).toString();

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Supprimer employee","Vous etes sure?",
                                  QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        if (em.supprimer(id)) {
            QSqlTableModel *model = em.afficher();
            ui->employeeList->setModel(model);
            ui->employeeList->hideColumn(model->fieldIndex("mdp"));
            ui->employeeList->hideColumn(model->fieldIndex("image"));
        } else {
            QMessageBox::warning(this, "erreur", "Failed to delete employee.");
        }
    }
}



void Gemployee::on_pushButton_clicked()
{
    QString filePath = QFileDialog::getOpenFileName(this, "Selectionner une image", "", "Images (*.png *.jpg *.jpeg *.bmp)");
    if (filePath.isEmpty()) return;

    QPixmap pixmap(filePath);
    ui->img->setPixmap(pixmap.scaled(ui->img->size(), Qt::KeepAspectRatio));

    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");
}



void Gemployee::on_sortButton_clicked()
{
    static bool ascending = true;
    QSqlQueryModel *model = em.sort(ascending);
    ui->employeeList->setModel(model);
    ascending = !ascending;
}



void Gemployee::search(const QString &text) {

    QSqlTableModel *model = nullptr;
    if (!model) {
        model = new QSqlTableModel();
        model->setTable("EMPLOYEE");
    }

    QString filter = QString("id LIKE '%%1%' OR "
                             "nom LIKE '%%1%' OR "
                             "prenom LIKE '%%1%' OR "
                             "email LIKE '%%1%' OR "
                             "poste LIKE '%%1%' OR "
                             "tel LIKE '%%1%' OR "
                             "salaire LIKE '%%1%'")
                         .arg(text);

    model->setFilter(filter);
    model->select();

    ui->employeeList->setModel(model);
}





void Gemployee::on_pdfButton_clicked()
{
    em.pdf();
}

void Gemployee::on_login_clicked()
{
    QString email = ui->leEmail_2->text();
    QString password = ui->leMdp->text();
    if (em.login(email, password)) {
        QString role = em.role(email);
        if (role == "admin" || role == "hr") {
            ui->stackedWidget->setCurrentIndex(0);
            showUi(true);
        } else {
            ui->stackedWidget->setCurrentIndex(0);
            showUi(false);
            disconnect(ui->employeeList, &QTableView::doubleClicked, this, &Gemployee::onRowDoubleClicked);
            ui->employeeList->setEditTriggers(QAbstractItemView::NoEditTriggers);

        }
    } else {
        QMessageBox::warning(this, "Login Failed", "Invalid email or password.");
    }

}
void Gemployee::showUi(bool show)
{
    QList<QWidget*> children = ui->employeeFormWidget->findChildren<QWidget*>();

    for (QWidget* child : children) {
        child->setVisible(show);
    }
    ui->statButton->setVisible(show);
}


void Gemployee::on_logoutButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}


void Gemployee::on_statButton_clicked() {
    ui->stackedWidget_2->setCurrentIndex(1);

    QChartView *chartView = em.createPieChart();
    chartView->setParent(ui->chartContainer);
    chartView->setGeometry(0, 0, ui->chartContainer->width(), ui->chartContainer->height());
    chartView->show();
}




void Gemployee::on_pushButton_2_clicked()
{
    ui->stackedWidget_2->setCurrentIndex(0);
}



