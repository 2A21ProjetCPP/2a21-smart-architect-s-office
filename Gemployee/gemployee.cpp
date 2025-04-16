#include "gemployee.h"
#include "./ui_gemployee.h"
#include <QSqlRecord>
#include <QRegularExpression>
#include <QtCharts/QChartView>
#include <QGraphicsDropShadowEffect>
#include <QInputDialog>
#include <opencv2/opencv.hpp>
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




void Gemployee::on_pushButton_clicked()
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
}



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
            Gemployee *newWindow = new Gemployee();
            newWindow->show();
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
        QMessageBox::warning(this, "Error", "Incorrect security question selected.");
        return;
    }

    QString answer = QInputDialog::getText(this, "Security Answer", "Enter the answer:");
    if (answer != correctAnswer) {
        QMessageBox::warning(this, "Error", "Incorrect answer.");
        return;
    }

    QString newPassword = QInputDialog::getText(this, "New Password", "Enter new password:");
    if (newPassword.isEmpty()) {
        QMessageBox::warning(this, "Error", "Password cannot be empty.");
        return;
    }

    if (em.resetPassword(email, newPassword)) {
        QMessageBox::information(this, "Success", "Password reset successfully.");
    } else {
        QMessageBox::warning(this, "Error", "Password reset failed.");
    }
}

void Gemployee::on_pushButton_3_clicked()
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
}
