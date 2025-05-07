#include "employee.h"
#include <QSqlError>




Employee::Employee(QString id, QString nom, QString prenom, QString email, QString poste, QString salaire, QString mdp, QString tel, QByteArray image, QString question, QString reponse) {
    this->id = id;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->poste = poste;
    this->salaire = salaire;
    this->mdp = mdp;
    this->tel = tel;
    this->image = image;
    this->question = question;
    this->reponse = reponse;
}

bool Employee::ajouter() {
    QSqlQuery query;

    query.prepare("INSERT INTO employee (id, nom, prenom, email, poste, salaire, mdp, tel, image, question, reponse) "
                  "VALUES (:id, :nom, :prenom, :email, :poste, :salaire, :mdp, :tel, :image, :question, :reponse)");

    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":poste", poste);
    query.bindValue(":salaire", salaire);
    query.bindValue(":mdp", mdp);
    query.bindValue(":tel", tel);
    query.bindValue(":question", question);
    query.bindValue(":reponse", reponse);
    query.bindValue(":image", image);

    return query.exec();

}

QSqlTableModel* Employee::afficher() {
    QSqlTableModel* model = new QSqlTableModel();
    model->setTable("EMPLOYEE");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    model->select();


    return model;
}

QSqlTableModel* Employee::search(const QString &text) {
    QSqlTableModel* model = new QSqlTableModel();
    model->setTable("EMPLOYEE");

    QString filter = QString("id LIKE '%1%'").arg(text + "%");
    model->setFilter(filter);
    model->select();

    return model;
}


QSqlTableModel* Employee::sort(bool ascending) {
    QSqlTableModel* model = new QSqlTableModel();
    model->setTable("EMPLOYEE");
    model->setEditStrategy(QSqlTableModel::OnFieldChange);
    Qt::SortOrder order = ascending ? Qt::AscendingOrder : Qt::DescendingOrder;
    model->setSort(model->fieldIndex("poste"), order);
    model->select();
    return model;
}



bool Employee::supprimer(QString id) {
    QSqlQuery query;
    query.prepare("DELETE FROM employee WHERE ID = :id");
    query.bindValue(":id", id);
    query.exec();

    return true;
}


QChartView* Employee::createPieChart() {
    QSqlQuery query;
    query.prepare("SELECT poste FROM employee");
    if (!query.exec()) {
        qWarning() << "Failed to execute query:" << query.lastError().text();
        return nullptr;
    }

    // Count number of employees per 'poste'
    QMap<QString, int> posteCounts;

    while (query.next()) {
        QString poste = query.value(0).toString();
        posteCounts[poste]++;
    }

    // Create pie series
    QPieSeries *series = new QPieSeries();

    // Add postes to the pie chart
    for (auto it = posteCounts.constBegin(); it != posteCounts.constEnd(); ++it) {
        if (it.value() > 0) {
            series->append(it.key(), it.value());
        }
    }

    // Customize pie slices (labels and percentages)
    for (QPieSlice *slice : series->slices()) {
        slice->setLabelVisible(true);
        slice->setLabel(QString("%1 (%2%)")
                            .arg(slice->label())
                            .arg(slice->percentage() * 100, 0, 'f', 1));
    }

    // Create and configure the chart
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Distribution des employés par poste");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    return chartView;
}



void Employee::pdf(){
    QString filePath = QFileDialog::getSaveFileName(nullptr, "Save PDF", "employee", "PDF Files (*.pdf)");
    if (filePath.isEmpty()) return;


    QPdfWriter pdfWriter(filePath);
    pdfWriter.setPageSize(QPageSize::A4);
    pdfWriter.setResolution(300);

    QPainter painter(&pdfWriter);
    painter.setFont(QFont("Arial", 12));

    int margin = 50;
    int titleHeight = 100;
    int extraSpacing = 80;
    int startX = margin;
    int startY = margin + titleHeight + extraSpacing;
    int tableWidth = pdfWriter.width() - 2 * margin;
    int rowHeight = 70;
    int colWidth = tableWidth / 6;


    painter.setFont(QFont("Arial", 20, QFont::Bold));
    painter.drawText(QRect(margin, margin, tableWidth, titleHeight), Qt::AlignCenter, "EMPLOYEE LIST");

    QSqlQuery query;
    if (!query.exec("SELECT id, nom, prenom, email, poste, salaire FROM EMPLOYEE")) {
        QMessageBox::critical(nullptr, "Query Error", "Failed to fetch employee data: " + query.lastError().text());
        return;
    }

    QSqlRecord record = query.record();
    int cols = record.count();
    if (cols == 0) {
        QMessageBox::warning(nullptr, "Export Failed", "No data found in database.");
        return;
    }

    painter.setPen(Qt::black);
    painter.setBrush(QColor(255, 180, 62));
    painter.setFont(QFont("Arial", 14, QFont::Medium));

    for (int col = 0; col < cols; ++col) {
        QRect rect(startX + col * colWidth, startY, colWidth, rowHeight);
        painter.drawRect(rect);
        painter.setPen(Qt::white);
        painter.drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter, record.fieldName(col).toUpper());
        painter.setPen(Qt::black);
    }

    startY += rowHeight;
    painter.setFont(QFont("Arial", 12));

    int rowCounter = 0;
    while (query.next()) {
        painter.setBrush(rowCounter % 2 == 0 ? QColor(220, 220, 220) : QColor(255, 255, 255));

        for (int col = 0; col < cols; ++col) {
            QRect rect(startX + col * colWidth, startY + rowCounter * rowHeight, colWidth, rowHeight);
            painter.drawRect(rect);
            painter.drawText(rect.adjusted(5, 5, -5, -5), Qt::AlignCenter | Qt::TextWordWrap, query.value(col).toString());
        }

        rowCounter++;
    }

    painter.end();
    QMessageBox::information(nullptr, "Success", "PDF Exported Successfully!");
}


bool Employee::login(QString email, QString password) {
    QSqlQuery query;
    query.prepare("SELECT mdp FROM employee WHERE email = :email");
    query.bindValue(":email", email);

    if (query.exec() && query.next()) {
        QString mdp = query.value(0).toString();
        return mdp == password;
    }
    return false;
}



QString Employee::role(const QString& email) {
    QSqlQuery query;
    query.prepare("SELECT poste FROM employee WHERE email = :email");
    query.bindValue(":email", email);

    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return QString();
}

QString Employee::getSecurityQuestion(QString email) {
    QSqlQuery query;
    query.prepare("SELECT question FROM employee WHERE email = :email");
    query.bindValue(":email", email);
    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return "";
}

QString Employee::getSecurityAnswer(QString email) {
    QSqlQuery query;
    query.prepare("SELECT reponse FROM employee WHERE email = :email");
    query.bindValue(":email", email);
    if (query.exec() && query.next()) {
        return query.value(0).toString();
    }
    return "";
}



bool Employee::resetPassword(QString email, QString newPassword) {
    QSqlQuery update;
    update.prepare("UPDATE employee SET mdp = :mdp WHERE email = :email");
    update.bindValue(":mdp", newPassword);
    update.bindValue(":email", email);
    return update.exec();
}

/*bool Employee::faceLogin(QWidget *parent) {
    QSqlQuery query("SELECT email, image FROM employee");
    QMap<QString, cv::Mat> faceMap;

    cv::CascadeClassifier faceCascade;
    if (!faceCascade.load("C:/Users/rabii/Documents/Gemployee/haarcascade_frontalface_default.xml")) {
        QMessageBox::critical(parent, "Error", "Failed to load Haar Cascade.");
        return false;
    }

    while (query.next()) {
        QString email = query.value(0).toString();
        QByteArray imgData = query.value(1).toByteArray();
        if (imgData.isEmpty()) continue;

        std::vector<uchar> data(imgData.begin(), imgData.end());
        cv::Mat img = cv::imdecode(data, cv::IMREAD_GRAYSCALE);
        if (img.empty()) continue;

        std::vector<cv::Rect> faces;
        faceCascade.detectMultiScale(img, faces);
        if (faces.empty()) continue;

        try {
            cv::Mat cropped = img(faces[0]);
            cv::resize(cropped, cropped, cv::Size(100, 100));
            faceMap[email] = cropped;
        } catch (...) {
            continue;
        }
    }

    if (faceMap.isEmpty()) {
        QMessageBox::warning(parent, "Error", "No valid faces in database.");
        return false;
    }

    cv::VideoCapture cap(0);
    if (!cap.isOpened()) {
        QMessageBox::warning(parent, "Error", "Cannot access webcam.");
        return false;
    }

    QMessageBox::information(parent, "Face Login", "Look at the camera...");

    QElapsedTimer timer;
    timer.start();

    while (timer.elapsed() < 8000) {
        cv::Mat frame;
        cap >> frame;
        if (frame.empty()) continue;

        cv::Mat gray;
        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
        std::vector<cv::Rect> liveFaces;
        faceCascade.detectMultiScale(gray, liveFaces);

        for (const auto& rect : liveFaces) {
            cv::Mat liveFace;
            try {
                liveFace = gray(rect);
                cv::resize(liveFace, liveFace, cv::Size(100, 100));
            } catch (...) {
                continue;
            }

            for (auto it = faceMap.begin(); it != faceMap.end(); ++it) {
                double score = cv::norm(liveFace, it.value(), cv::NORM_L2);
                if (score < 3000.0) {
                    matchedEmail = it.key();
                    cap.release();
                    return true;
                }
            }
        }

        QCoreApplication::processEvents();
    }

    cap.release();
    QMessageBox::warning(parent, "Failed", "Face not recognized.");
    return false;
}*/






