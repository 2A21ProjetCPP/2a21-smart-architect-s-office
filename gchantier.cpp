#include "gchantier.h"
#include "./ui_gchantier.h"

Gchantier::Gchantier(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::Gchantier)
{
    ui->setupUi(this);

    view = new Qt3DExtras::Qt3DWindow();
    container = QWidget::createWindowContainer(view, ui->modelWidget);
    container->setMinimumSize(ui->modelWidget->size());
    QVBoxLayout *layout = new QVBoxLayout(ui->modelWidget);
    ui->modelWidget->setLayout(layout);
    layout->addWidget(container);

    rootEntity = new Qt3DCore::QEntity();

    Qt3DRender::QCamera *camera = view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 0, 40.0f));
    camera->setViewCenter(QVector3D(0, 0, 0));

    Qt3DCore::QEntity *lightEntity = new Qt3DCore::QEntity(rootEntity);
    Qt3DRender::QPointLight *light = new Qt3DRender::QPointLight(lightEntity);
    light->setColor(Qt::white);
    light->setIntensity(1.0f);
    Qt3DCore::QTransform *lightTransform = new Qt3DCore::QTransform(lightEntity);
    lightTransform->setTranslation(QVector3D(0, 0, 40.0f));
    lightEntity->addComponent(light);
    lightEntity->addComponent(lightTransform);

    mesh = new Qt3DRender::QMesh();
    Qt3DCore::QEntity *meshEntity = new Qt3DCore::QEntity(rootEntity);
    meshEntity->addComponent(mesh);
    Qt3DExtras::QPhongMaterial *material = new Qt3DExtras::QPhongMaterial(meshEntity);
    material->setDiffuse(Qt::white);
    meshEntity->addComponent(material);

    view->setRootEntity(rootEntity);

    connection = new Connection();
    connection->createconnect();



    model = new QSqlTableModel(this);
    model->setTable("PROJETARCHI.CHANTIERS");
    model->setEditStrategy(QSqlTableModel::OnManualSubmit);
    model->select();

    displayModel = new QSqlQueryModel(this);

    todoSqlModel = new QSqlTableModel(this);
    todoSqlModel->setTable("PROJETARCHI.INTERVENIR");
    todoSqlModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    todoSqlModel->select();

    todoDisplayModel = new QSqlQueryModel(this);

    chantier = new Chantier(model, displayModel, todoSqlModel, todoDisplayModel, this);

    chantier->displayTable();
    ui->chantierTable->setModel(displayModel);
    ui->chantierTable->horizontalHeader()->setStretchLastSection(true);
    ui->chantierTable->verticalHeader()->setVisible(false);
    ui->chantierTable->setSortingEnabled(true);
    ui->chantierTable->horizontalHeader()->setSectionsClickable(true);
    ui->chantierTable->horizontalHeader()->setSortIndicatorShown(true);
    ui->chantierTable->setItemDelegateForColumn(5, new Chantier::ImageDelegate(ui->chantierTable));
    ui->chantierTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Stretch);
    ui->chantierTable->horizontalHeader()->setMinimumSectionSize(300);
    ui->chantierTable->verticalHeader()->setDefaultSectionSize(200);

    chantier->displayTasks();
    ui->todoTable->setModel(todoDisplayModel);
    ui->todoTable->horizontalHeader()->setStretchLastSection(true);
    ui->todoTable->verticalHeader()->setVisible(false);
    ui->todoTable->setSortingEnabled(false);
    ui->todoTable->horizontalHeader()->setSectionsClickable(true);
    ui->todoTable->horizontalHeader()->setSortIndicatorShown(true);

    selectedChantierId = -1;
    isUpdateMode = false;
    updateId = -1;

    chantier->initPieChart(ui->chartContainer);

    connect(ui->addImage, &QPushButton::clicked, this, &Gchantier::on_addImage_clicked);
    connect(ui->confirmButton, &QPushButton::clicked, this, &Gchantier::on_confirmButton_clicked);
    connect(ui->leSearch, &QLineEdit::textChanged, this, &Gchantier::on_leSearch_textChanged);
    connect(ui->chantierTable, &QTableView::doubleClicked, this, &Gchantier::on_chantierTable_doubleClicked);
    connect(ui->chantierTable, &QTableView::clicked, this, &Gchantier::on_chantierTable_clicked);
    connect(ui->pdfButton, &QPushButton::clicked, this, &Gchantier::on_pdfButton_clicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &Gchantier::on_cancelButton_clicked);
    connect(ui->sortButton, &QPushButton::clicked, this, &Gchantier::on_sortButton_clicked);
    connect(ui->AddTask, &QPushButton::clicked, this, &Gchantier::on_AddTask_clicked);
    connect(ui->ConfirmTask, &QPushButton::clicked, this, &Gchantier::on_ConfirmTask_clicked);
    connect(ui->todoTable, &QTableView::doubleClicked, this, &Gchantier::on_todoTable_doubleClicked);
    connect(ui->GenerateButton, &QPushButton::clicked, this, &Gchantier::on_GenerateButton_clicked);

}

Gchantier::~Gchantier()
{
    if (model) {
        model->clear();
        delete model;
        model = nullptr;
    }

    if (displayModel) {
        delete displayModel;
        displayModel = nullptr;
    }

    if (todoSqlModel) {
        todoSqlModel->clear();
        delete todoSqlModel;
        todoSqlModel = nullptr;
    }

    if (todoDisplayModel) {
        delete todoDisplayModel;
        todoDisplayModel = nullptr;
    }

    if (chantier) {
        delete chantier;
        chantier = nullptr;
    }

    if (connection) {
        QSqlDatabase::database().close();
        QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
        delete connection;
        connection = nullptr;
    }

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
    if (ui->leName->text().isEmpty() || ui->leLocation->text().isEmpty() || ui->lePriority->text().isEmpty() || ui->leProjectId->text().isEmpty()) {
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
        chantier->create(ui->leName->text(), ui->leLocation->text(), ui->teDescription->toPlainText(), priority, imageData, ui->leProjectId->text().toInt());
    }

    ui->leName->clear();
    ui->leLocation->clear();
    ui->teDescription->clear();
    ui->image->clear();
    ui->lePriority->clear();
    ui->leProjectId->clear();
    blueprintPath.clear();
    isUpdateMode = false;
    updateId = -1;
    ui->groupBox->setTitle("Add ConstructionSite");
    chantier->displayTable();
    chantier->updatePieChart();
}


void Gchantier::on_chantierTable_doubleClicked(const QModelIndex &index)
{
    QString constructionName = displayModel->data(displayModel->index(index.row(), 1)).toString();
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
        int id = displayModel->data(displayModel->index(index.row(), 0)).toInt();
        chantier->deleteRow(id);
        chantier->displayTable();
        chantier->updatePieChart();
    }
}

void Gchantier::on_chantierTable_clicked(const QModelIndex &index)
{
    isUpdateMode = true;
    ui->groupBox->setTitle("Update ConstructionSite");

    updateId = displayModel->data(displayModel->index(index.row(), 0)).toInt();
    selectedChantierId = updateId;
    QString name = displayModel->data(displayModel->index(index.row(), 1)).toString();
    QString location = displayModel->data(displayModel->index(index.row(), 2)).toString();
    QString description = displayModel->data(displayModel->index(index.row(), 3)).toString();
    QString priority = displayModel->data(displayModel->index(index.row(), 4)).toString();
    QByteArray blueprintData = displayModel->data(displayModel->index(index.row(), 5)).toByteArray();
    int ProjetID = displayModel->data(displayModel->index(index.row(), 6)).toInt();

    ui->leName->setText(name);
    ui->leLocation->setText(location);
    ui->teDescription->setPlainText(description);
    ui->lePriority->setText(priority);
    ui->leProjectId->setText(QString::number(ProjetID));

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
    ui->leProjectId->clear();
    ui->groupBox->setTitle("Add ConstructionSite");
}

void Gchantier::on_leSearch_textChanged(const QString &text){
    chantier->search(text);
    chantier->updatePieChart();
}

void Gchantier::on_sortButton_clicked()
{
    static Qt::SortOrder sortOrder = Qt::AscendingOrder;
    sortOrder = (sortOrder == Qt::AscendingOrder) ? Qt::DescendingOrder : Qt::AscendingOrder;
    chantier->sortByPriority(sortOrder);
    ui->chantierTable->horizontalHeader()->setSortIndicator(4, sortOrder);
    chantier->updatePieChart();
}

void Gchantier::on_pdfButton_clicked()
{
    chantier->generatePdf();
}

void Gchantier::on_AddTask_clicked()
{
    ui->leEmployeeID->clear();
    ui->leTask->clear();
    ui->comboBox->setCurrentIndex(0);
    ui->stackedWidget_2->setCurrentIndex(1);
}


void Gchantier::on_ConfirmTask_clicked()
{
    if (ui->leEmployeeID->text().isEmpty() ||
        ui->leChantierID->text().isEmpty() ||
        ui->leTask->text().isEmpty())
    {
        QMessageBox::warning(this, tr("input Error"), tr("please fill all required fields."));
        return;
    }

    int employeeId = ui->leEmployeeID->text().toInt();
    int chantierId = ui->leChantierID->text().toInt();
    QString taskName = ui->leTask->text();
    QString status = ui->comboBox->currentText();

    chantier->createTask(employeeId, chantierId, taskName, status);

    ui->leEmployeeID->clear();
    ui->leChantierID->clear();
    ui->leTask->clear();
    chantier->displayTasks();

    QMessageBox::information(this, tr("task added"), tr("task added successfully."));

    ui->stackedWidget_2->setCurrentIndex(0);
}


void Gchantier::on_todoTable_doubleClicked(const QModelIndex &index)
{
    int row = index.row();
    int employeeId = todoDisplayModel->data(todoDisplayModel->index(row, 0)).toInt();
    int chantierId = todoDisplayModel->data(todoDisplayModel->index(row, 1)).toInt();
    QString taskName = todoDisplayModel->data(todoDisplayModel->index(row, 2)).toString();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        tr("confirm Deletion"),
        tr("are you sure you want to delete the task '%1'?").arg(taskName),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        chantier->deleteTask(employeeId, chantierId);
        chantier->displayTasks();
    }
}

void Gchantier::on_pushButton_10_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void Gchantier::on_pushButton_11_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
}

void Gchantier::on_addPromptImage_clicked()
{
    QString fileName = QFileDialog::getOpenFileName(this, tr("Select Image"), QDir::homePath(), tr("Images (*.png *.jpg *.jpeg *.bmp)"));
    if (!fileName.isEmpty()) {
        QImage image(fileName);
        if (image.isNull()) {
            QMessageBox::warning(this, tr("error"), tr("invalid image file selected."));
            return;
        }

        const int maxSize = 512;
        if (image.width() > maxSize || image.height() > maxSize) {
            image = image.scaled(maxSize, maxSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QString resizedPath = QCoreApplication::applicationDirPath() + "/resized_prompt.png";
            if (!image.save(resizedPath, "PNG")) {
                QMessageBox::warning(this, tr("error"), tr("failed to save resized image."));
                return;
            }
            promptImagePath = resizedPath;
            QMessageBox::information(this, tr("info"), tr("image resized to %1x%1 to optimize performance.").arg(maxSize));
        } else {
            promptImagePath = fileName;
        }

        QPixmap pixmap = QPixmap::fromImage(image);
        ui->promptImage->setPixmap(pixmap.scaled(ui->promptImage->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation));
    }
}

void Gchantier::on_GenerateButton_clicked()
{
    if (promptImagePath.isEmpty()) {
        QMessageBox::warning(this, tr("Error"), tr("No image selected."));
        return;
    }

    QFileInfo fileInfo(promptImagePath);
    if (fileInfo.size() > 10 * 1024 * 1024) {
        QMessageBox::warning(this, tr("warning"), tr("large image file may cause memory issues."));
        return;
    }

    ui->GenerateButton->setEnabled(false);
    QApplication::setOverrideCursor(Qt::WaitCursor);

    QString pythonScript = QCoreApplication::applicationDirPath() + "/generate_model.py";
    QString outputPath = QCoreApplication::applicationDirPath() + "/output.obj";

    QProcess *process = new QProcess(this);
    QStringList arguments;
    arguments << pythonScript << promptImagePath << outputPath;

    connect(process, &QProcess::finished, this, [this, process, outputPath](int exitCode, QProcess::ExitStatus exitStatus) {
        if (exitStatus == QProcess::NormalExit && exitCode == 0) {
            mesh->setSource(QUrl());
            mesh->setSource(QUrl::fromLocalFile(outputPath));
        } else {
            QString error = process->readAllStandardError();
            QMessageBox::warning(this, tr("error"), tr("failed to generate 3D model: %1").arg(error));
        }
        ui->GenerateButton->setEnabled(true);
        QApplication::restoreOverrideCursor();
        process->deleteLater();
    });

    connect(process, &QProcess::errorOccurred, this, [this, process](QProcess::ProcessError error) {
        QMessageBox::warning(this, tr("error"), tr("process error: %1").arg(process->errorString()));
        ui->GenerateButton->setEnabled(true);
        QApplication::restoreOverrideCursor();
        process->deleteLater();
    });

    process->start("python", arguments);
}
