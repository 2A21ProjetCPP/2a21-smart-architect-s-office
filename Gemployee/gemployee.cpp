#include "gemployee.h"
#include "./ui_gemployee.h"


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

    Employee e(id, nom, prenom, email, poste, salaire, mdp, tel, imageData);

    if (e.ajouter()) {
        QMessageBox::information(this, "Success", "Employee added successfully!");

        ui->leCin->clear();
        ui->leNom->clear();
        ui->lePrenom->clear();
        ui->leEmail->clear();
        ui->leRole->clear();
        ui->leSalaire->clear();
        ui->leTel->clear();
        ui->img->clear();


        QSqlTableModel *model = em.afficher();
        if (model) {
            ui->employeeList->setModel(model);
            ui->employeeList->hideColumn(model->fieldIndex("mdp"));
            ui->employeeList->hideColumn(model->fieldIndex("image"));
        }

    } else {
        QMessageBox::warning(this, "Error", "Failed to add employee.");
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
    QString filePath = QFileDialog::getOpenFileName(this, "Select an Image", "", "Images (*.png *.jpg *.jpeg *.bmp)");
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



























