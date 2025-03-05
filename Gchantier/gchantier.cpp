#include "gchantier.h"
#include "./ui_gchantier.h"

Gchantier::Gchantier(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::Gchantier)
{
    ui->setupUi(this);

    connection = new Connection();
    connection->createconnect();

    model = new QSqlTableModel(this);
    model->setTable("PROJETARCHI.CHANTIERS");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "NAME");
    model->setHeaderData(2, Qt::Horizontal, "LOCALISATION");
    model->setHeaderData(3, Qt::Horizontal, "DESCRIPTION");
    model->setHeaderData(4, Qt::Horizontal, "PRIORITY");
    model->setHeaderData(5, Qt::Horizontal, "BLUEPRINT");

    ui->chantierTable->setModel(model);
    ui->chantierTable->horizontalHeader()->setStretchLastSection(true);
    ui->chantierTable->verticalHeader()->setVisible(false);
    ui->chantierTable->setSortingEnabled(false);
    ui->chantierTable->horizontalHeader()->setSectionsClickable(true);
    ui->chantierTable->horizontalHeader()->setSortIndicatorShown(true);
    ui->chantierTable->setItemDelegateForColumn(5, new Chantier::ImageDelegate(ui->chantierTable));

    ui->chantierTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    ui->chantierTable->horizontalHeader()->setMinimumSectionSize(300);
    ui->chantierTable->verticalHeader()->setDefaultSectionSize(200);

    /*todoModel = new QSqlTableModel(this);
    todoModel->setTable("PROJETARCHI.");
    todoModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    todoModel->select();

    todoModel->setHeaderData(0, Qt::Horizontal, "EMPLOYEE ID");
    todoModel->setHeaderData(1, Qt::Horizontal, "PLANNED");
    todoModel->setHeaderData(2, Qt::Horizontal, "IN PROGRESS");
    todoModel->setHeaderData(3, Qt::Horizontal, "DONE"); when db is ready*/

    todoModel = new QStandardItemModel(this);
    todoModel->setColumnCount(4);
    todoModel->setHorizontalHeaderLabels({"EMPLOYEE ID", "PLANNED", "IN PROGRESS", "DONE"});;

    ui->todoTable->setModel(todoModel);
    ui->todoTable->horizontalHeader()->setStretchLastSection(true);
    ui->todoTable->verticalHeader()->setVisible(false);
    ui->todoTable->setSortingEnabled(false);
    ui->todoTable->horizontalHeader()->setSectionsClickable(true);
    ui->todoTable->horizontalHeader()->setSortIndicatorShown(true);

    chantier = new Chantier(model, this);

    connect(ui->addImage, &QPushButton::clicked, this, &Gchantier::on_addImage_clicked);
    connect(ui->confirmButton, &QPushButton::clicked, this, &Gchantier::on_confirmButton_clicked);
    connect(ui->leSearch, &QLineEdit::textChanged, this, &Gchantier::on_leSearch_textChanged);
    connect(ui->chantierTable, &QTableView::doubleClicked, this, &Gchantier::on_chantierTable_doubleClicked);

    isUpdateMode = false;
    updateId = -1;

    chantier->displayTable();
}

Gchantier::~Gchantier()
{
    if (model) {
        model->clear();
        delete model;
        model = nullptr;
    }

    if (todoModel) {
        todoModel->clear();
        delete todoModel;
        todoModel = nullptr;
    }

    if (chantier) {
        delete chantier;
        chantier = nullptr;
    }

    QSqlDatabase::database().close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);

    delete connection;
    delete ui;
}

void Gchantier::on_addImage_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(
        this,
        tr("select blueprint image"),
        QDir::homePath(),
        tr("images (*.png *.jpg *.jpeg *.bmp)")
        );
    if (!fileName.isEmpty()) {
        QPixmap pixmap(fileName);
        if (!pixmap.isNull()) {
            blueprintPath = fileName;
            ui->image->setPixmap(pixmap.scaled(ui->image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
        } else {
            QMessageBox::warning(this, tr("error"), tr("invalid image file selected."));
            blueprintPath.clear();
        }
    }
}

void Gchantier::on_confirmButton_clicked()
{
    if (ui->leName->text().isEmpty() || ui->leLocation->text().isEmpty() || ui->lePriority->text().isEmpty()) {
        QMessageBox::warning(this, tr("input error"), tr("please fill all required fields"));
        return;
    }

    QString priority = ui->lePriority->text().toLower();
    if (priority != "low" && priority != "medium" && priority != "high") {
        QMessageBox::warning(this, tr("input error"), tr("priority must be 'low', 'medium', or 'high'"));
        return;
    }

    QByteArray imageData;
    if (!blueprintPath.isEmpty() && QFile::exists(blueprintPath)) {
        QFile file(blueprintPath);
        if (file.open(QIODevice::ReadOnly)) {
            imageData = file.readAll();
            file.close();
        }
    }

    if (isUpdateMode) {
        chantier->update(updateId, ui->leName->text(), ui->leLocation->text(), ui->teDescription->toPlainText(), priority, imageData);
    } else {
        chantier->create(ui->leName->text(), ui->leLocation->text(), ui->teDescription->toPlainText(), priority, imageData);
    }

    ui->leName->clear();
    ui->leLocation->clear();
    ui->teDescription->clear();
    ui->image->clear();
    ui->lePriority->clear();
    blueprintPath.clear();
    isUpdateMode = false;
    updateId = -1;
    ui->groupBox->setTitle("Add ConstructionSite");
    chantier->displayTable();
}

void Gchantier::on_leSearch_textChanged(const QString &text)
{
    chantier->search(text);
}

void Gchantier::on_chantierTable_doubleClicked(const QModelIndex &index)
{
    QString constructionName = model->data(model->index(index.row(), 1)).toString();
    if (constructionName.isEmpty()) {
        constructionName = "this row";
    }

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        tr("confirm deletion"),
        tr("are you sure you want to delete '%1'?").arg(constructionName),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        int id = model->data(model->index(index.row(), 0)).toInt();
        chantier->deleteRow(id);
        chantier->displayTable();
    }
}


void Gchantier::on_chantierTable_clicked(const QModelIndex &index)
{
    isUpdateMode = true;
    ui->groupBox->setTitle("Update ConstructionSite");

    updateId = model->data(model->index(index.row(), 0)).toInt();
    QString name = model->data(model->index(index.row(), 1)).toString();
    QString location = model->data(model->index(index.row(), 2)).toString();
    QString description = model->data(model->index(index.row(), 3)).toString();
    QString priority = model->data(model->index(index.row(), 4)).toString();
    QByteArray blueprintData = model->data(model->index(index.row(), 5)).toByteArray();

    ui->leName->setText(name);
    ui->leLocation->setText(location);
    ui->teDescription->setPlainText(description);
    ui->lePriority->setText(priority);

    if (!blueprintData.isEmpty()) {
        QPixmap pixmap;
        if (pixmap.loadFromData(blueprintData)) {
            ui->image->setPixmap(pixmap.scaled(ui->image->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
            QFile file(blueprintPath);
            if (file.open(QIODevice::WriteOnly)) {
                file.write(blueprintData);
                file.close();
            }
        } else {
            ui->image->clear();
            blueprintPath.clear();
        }
    } else {
        ui->image->clear();
        blueprintPath.clear();
    }
}


void Gchantier::on_cancelButton_clicked()
{
    isUpdateMode = false;
    updateId = -1;
    ui->leName->clear();
    ui->leLocation->clear();
    ui->teDescription->clear();
    ui->image->clear();
    ui->lePriority->clear();
    ui->image->clear();
    blueprintPath.clear();
    ui->groupBox->setTitle("Add ConstructionSite");
}


void Gchantier::on_sortButton_clicked()
{
}

