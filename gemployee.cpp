#include "gemployee.h"
#include "./ui_gemployee.h"
#include <QSqlRecord>
#include <QRegularExpression>
#include <QtCharts/QChartView>
#include <QGraphicsDropShadowEffect>
#include <QInputDialog>
//#include <opencv2/opencv.hpp>
#include <QBuffer>
#include <QImage>




Gemployee::Gemployee(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Gemployee), em("", "", "", "", "", "", "", "",imageData, "", "")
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
    ui->emailIcon_2->setParent(ui->leEmail_3);
    ui->cinIcon->setParent(ui->leCin_2);
    ui->telIcon->setParent(ui->leTel_2);
    int iconX = 6;
    int iconSize = 20;
    int iconY = (ui->leEmail_2->height() - iconSize) / 2;
    ui->emailIcon->move(iconX, iconY);
    ui->mdpIcon->move(iconX, iconY);
    ui->emailIcon_2->move(iconX, iconY);
    ui->cinIcon->move(iconX, iconY);
    ui->telIcon->move(iconX, iconY);

    ui->leQuestion->addItems({
        "Quelle est votre couleur préférée ?",
        "Quel est le nom de votre premier animal ?",
        "Quel est le nom de votre film préféré ?",
        "Quel est le nom de votre ville natale ?",
        "Quelle est la profession de votre père ?",
        "Quelle est votre chanson préférée ?"
    });

    view = new Qt3DExtras::Qt3DWindow();
    container = QWidget::createWindowContainer(view);
    container->show();


    rootEntity = new Qt3DCore::QEntity();

    Qt3DRender::QCamera *camera = view->camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 0, 40.0f));
    camera->setViewCenter(QVector3D(0, 0, 0));

    Qt3DExtras::QOrbitCameraController *camController = new Qt3DExtras::QOrbitCameraController(rootEntity);
    camController->setLinearSpeed( 50.0f );
    camController->setLookSpeed( 180.0f );
    camController->setCamera(camera);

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

    connect(ui->addImage, &QPushButton::clicked, this, &Gemployee::on_addImage_clicked);
    connect(ui->confirmButton_5, &QPushButton::clicked, this, &Gemployee::on_confirmButton_5_clicked);
    connect(ui->leSearch_2, &QLineEdit::textChanged, this, &Gemployee::on_leSearch_2_textChanged);
    connect(ui->chantierTable, &QTableView::doubleClicked, this, &Gemployee::on_chantierTable_doubleClicked);
    connect(ui->chantierTable, &QTableView::clicked, this, &Gemployee::on_chantierTable_clicked);
    connect(ui->pdfButton_2, &QPushButton::clicked, this, &Gemployee::on_pdfButton_2_clicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &Gemployee::on_cancelButton_clicked);
    connect(ui->sortButton_2, &QPushButton::clicked, this, &Gemployee::on_sortButton_2_clicked);
    connect(ui->AddTask, &QPushButton::clicked, this, &Gemployee::on_AddTask_clicked);
    connect(ui->ConfirmTask, &QPushButton::clicked, this, &Gemployee::on_ConfirmTask_clicked);
    connect(ui->todoTable, &QTableView::doubleClicked, this, &Gemployee::on_todoTable_doubleClicked);
    connect(ui->GenerateButton, &QPushButton::clicked, this, &Gemployee::on_GenerateButton_clicked);


}

Gemployee::~Gemployee()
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
    QString question = ui->leQuestion->currentText();
    QString reponse = ui->leReponse->text();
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

    Employee e(id, nom, prenom, email, poste, salaire, mdp, tel, imageData, question, reponse);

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
        ui->leQuestion->clear();
        ui->leReponse->clear();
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

    QMessageBox msgBox;
    msgBox.setWindowTitle("");
    msgBox.setText("Que souhaitez-vous faire avec cet employé ?");

    QPushButton *updateButton = msgBox.addButton("Modifier", QMessageBox::AcceptRole);
    QPushButton *deleteButton = msgBox.addButton("Supprimer", QMessageBox::RejectRole);


    msgBox.exec();

    if (msgBox.clickedButton() == deleteButton) {
        if (em.supprimer(id)) {
            QSqlTableModel *model = em.afficher();
            ui->employeeList->setModel(model);
            ui->employeeList->hideColumn(model->fieldIndex("mdp"));
            ui->employeeList->hideColumn(model->fieldIndex("image"));
        } else {
            QMessageBox::warning(this, "Erreur", "Échec de suppression.");
        }

    }
}




/*void Gemployee::on_pushButton_clicked()
{
    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        QMessageBox::warning(this, "Erreur", "Impossible d'accéder à la caméra.");
        return;
    }

    cv::Mat frame;

    while (true) {
        cap >> frame;
        if (frame.empty()) continue;

        cv::imshow("Camera", frame);
        int key = cv::waitKey(1);

        if (key == 's') {
            break;
        }
        if (key == 27) {
            cap.release();
            cv::destroyAllWindows();
            return;
        }
    }

    cap.release();
    cv::destroyAllWindows();

    cv::cvtColor(frame, frame, cv::COLOR_BGR2RGB);
    QImage qimg(frame.data, frame.cols, frame.rows, frame.step, QImage::Format_RGB888);
    QPixmap pixmap = QPixmap::fromImage(qimg);

    ui->img->setPixmap(pixmap.scaled(ui->img->size(), Qt::KeepAspectRatio));

    QBuffer buffer(&imageData);
    buffer.open(QIODevice::WriteOnly);
    pixmap.save(&buffer, "PNG");
}*/



void Gemployee::on_sortButton_clicked()
{
    static bool ascending = true;
    QSqlQueryModel *model = em.sort(ascending);
    ui->employeeList->setModel(model);
    ascending = !ascending;
}



void Gemployee::search(const QString &text) {
    QSqlTableModel* model = em.search(text);
    ui->employeeList->setModel(model);
    ui->employeeList->hideColumn(model->fieldIndex("mdp"));
    ui->employeeList->hideColumn(model->fieldIndex("image"));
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




void Gemployee::on_forgot_clicked()
{
    QString email = QInputDialog::getText(this, "Password Recovery", "Enter your email:");
    if (email.isEmpty()) return;

    QString correctQuestion = em.getSecurityQuestion(email);
    if (correctQuestion.isEmpty()) {
        QMessageBox::warning(this, "Error", "No account found with this email.");
        return;
    }

    QString correctAnswer = em.getSecurityAnswer(email);


    QComboBox* combo = new QComboBox();
    combo->addItems({
        "Quelle est votre couleur préférée ?",
        "Quel est le nom de votre premier animal ?",
        "Quel est le nom de votre film préféré ?",
        "Quel est le nom de votre ville natale ?",
        "Quelle est la profession de votre père ?",
        "Quelle est votre chanson préférée ?"
    });

    combo->setStyleSheet(R"(
        QComboBox {
            font-family: "Segoe UI", "Arial", sans-serif;
            font-size: 14px;
            border: 2px solid #d1d1d1;
            border-radius: 6px;
            padding: 3px;
            background-color: #f7f7f7;
            selection-background-color: #3498db;
            color: #333;
            transition: border-color 0.3s ease-in-out;
        }

        QComboBox::drop-down {
                border: none;
                background: transparent;
                width: 20px;
            }

            QComboBox::down-arrow {
                image: url(:/icons/Assets/arrow-down.png);
                width: 12px;
                height: 12px;
            }

        QComboBox:hover {
            border: 2px solid #b0b0b0;
        }


        QComboBox:focus {
            border: 2px solid #FFB43E;
            background-color: #ffffff;
        }
    )");

    QWidget widget;
    QVBoxLayout* layout = new QVBoxLayout(&widget);
    QLabel* label = new QLabel("Choose your security question:");
    layout->addWidget(label);
    layout->addWidget(combo);

    QDialog dialog(this);
    dialog.setWindowTitle("Security Question Verification");
    dialog.setLayout(layout);

    QDialogButtonBox* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    QObject::connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() != QDialog::Accepted) return;

    QString selectedQuestion = combo->currentText();

    if (selectedQuestion != correctQuestion) {
        QMessageBox::warning(this, "Error", "Question de securite incorrect.");
        return;
    }

    QString answer = QInputDialog::getText(this, "Reponse de securite", "Entrer la reponse:");
    if (answer != correctAnswer) {
        QMessageBox::warning(this, "Error", "Reponse Incorrect.");
        return;
    }

    QString newPassword = QInputDialog::getText(this, "New Password", "Enter new password:");
    if (newPassword.isEmpty()) {
        QMessageBox::warning(this, "Error", "Mot de passe invalide.");
        return;
    }

    if (em.resetPassword(email, newPassword)) {
        QMessageBox::information(this, "Success", "Mot de passe change.");
    } else {
        QMessageBox::warning(this, "Error", "Changement errone.");
    }
}

/*void Gemployee::on_pushButton_3_clicked()
{
    if (em.faceLogin(this)) {
        QString email = em.matchedEmail;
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

        QMessageBox::information(this, "Success", "Logged in as: " + email);
    }
}*/

void Gemployee::on_addImage_clicked()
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

void Gemployee::on_confirmButton_5_clicked()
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


void Gemployee::on_chantierTable_doubleClicked(const QModelIndex &index)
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

void Gemployee::on_chantierTable_clicked(const QModelIndex &index)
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


void Gemployee::on_cancelButton_clicked()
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

void Gemployee::on_leSearch_2_textChanged(const QString &text){
    chantier->search(text);
    chantier->updatePieChart();
}

void Gemployee::on_sortButton_2_clicked()
{
    static Qt::SortOrder sortOrder = Qt::AscendingOrder;
    sortOrder = (sortOrder == Qt::AscendingOrder) ? Qt::DescendingOrder : Qt::AscendingOrder;
    chantier->sortByPriority(sortOrder);
    ui->chantierTable->horizontalHeader()->setSortIndicator(4, sortOrder);
    chantier->updatePieChart();
}

void Gemployee::on_pdfButton_2_clicked()
{
    chantier->generatePdf();
}

void Gemployee::on_AddTask_clicked()
{
    ui->leEmployeeID->clear();
    ui->leTask->clear();
    ui->comboBox->setCurrentIndex(0);
    ui->todoStacked->setCurrentIndex(1);
}


void Gemployee::on_ConfirmTask_clicked()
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

    ui->todoStacked->setCurrentIndex(0);
}


void Gemployee::on_todoTable_doubleClicked(const QModelIndex &index)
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

void Gemployee::on_goPage1_clicked()
{
    ui->chantierStacked->setCurrentIndex(0);
}


void Gemployee::on_goPage2_clicked()
{
    ui->chantierStacked->setCurrentIndex(1);
}

void Gemployee::on_addPromptImage_clicked()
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

void Gemployee::on_GenerateButton_clicked()
{
    if (promptImagePath.isEmpty()) {
        QMessageBox::warning(this, tr("error"), tr("no image selected."));
        return;
    }
    //fix path for multiple displays
    QString outputPath = QCoreApplication::applicationDirPath() + "/output.obj";
    mesh->setSource(QUrl());
    mesh->setSource(QUrl::fromLocalFile(outputPath));
}
void Gemployee::on_goToEmployee_clicked()
{
    ui->stackedWidget->setCurrentIndex(0);
}


void Gemployee::on_constructionSiteButton_clicked()
{
    ui->stackedWidget->setCurrentIndex(2);
}

