#include "employee.h"
#include <QSqlError>




Employee::Employee(QString id, QString nom, QString prenom, QString email, QString poste, QString salaire, QString mdp, QString tel, QByteArray image) {
    this->id = id;
    this->nom = nom;
    this->prenom = prenom;
    this->email = email;
    this->poste = poste;
    this->salaire = salaire;
    this->mdp = mdp;
    this->tel = tel;
    this->image = image;
}

bool Employee::ajouter() {
    QSqlQuery query;

    query.prepare("INSERT INTO employee (id, nom, prenom, email, poste, salaire, mdp, tel, image) "
                  "VALUES (:id, :nom, :prenom, :email, :poste, :salaire, :mdp, :tel, :image)");

    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":email", email);
    query.bindValue(":poste", poste);
    query.bindValue(":salaire", salaire);
    query.bindValue(":mdp", mdp);
    query.bindValue(":tel", tel);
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



void Employee::pdf(){
    QString filePath = QFileDialog::getSaveFileName(nullptr, "Save PDF", "employee", "PDF Files (*.pdf)");
    if (filePath.isEmpty()) return;



    // Set up PDF writer with A4 page size
    QPdfWriter pdfWriter(filePath);
    pdfWriter.setPageSize(QPageSize::A4);
    pdfWriter.setResolution(300);

    QPainter painter(&pdfWriter);
    painter.setFont(QFont("Arial", 12));

    // **Define margins & spacing**
    int margin = 50;
    int titleHeight = 100;
    int extraSpacing = 80;
    int startX = margin;
    int startY = margin + titleHeight + extraSpacing;
    int tableWidth = pdfWriter.width() - 2 * margin;
    int rowHeight = 70;
    int colWidth = tableWidth / 6;
    // **Draw Title**
    painter.setFont(QFont("Arial", 20, QFont::Bold));
    painter.drawText(QRect(margin, margin, tableWidth, titleHeight), Qt::AlignCenter, "EMPLOYEE LIST");

    QSqlQuery query;
    if (!query.exec("SELECT id, nom, prenom, email, poste, salaire FROM EMPLOYEE")) {
        QMessageBox::critical(nullptr, "Query Error", "Failed to fetch employee data: " + query.lastError().text());
        return;
    }

    // Get column count
    QSqlRecord record = query.record();
    int cols = record.count();
    if (cols == 0) {
        QMessageBox::warning(nullptr, "Export Failed", "No data found in database.");
        return;
    }

    // **Draw Table Headers**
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

    // Move down for rows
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


QChartView* Employee::createPieChart() {
    QSqlQuery query;
    query.prepare("SELECT salaire, COUNT(*) FROM employee GROUP BY salaire");
    if (!query.exec()) {
        qWarning() << "Failed to execute query:" << query.lastError().text();
        return nullptr;
    }

    QPieSeries *series = new QPieSeries();

    while (query.next()) {
        QString salaire = query.value(0).toString().trimmed();
        int count = query.value(1).toInt();

        QString label = salaire + " DT";
        series->append(label, count);
    }

    for (QPieSlice *slice : series->slices()) {
        slice->setLabelVisible(true);
        slice->setLabel(QString("%1 (%2%)")
                            .arg(slice->label())
                            .arg(slice->percentage() * 100, 0, 'f', 1));
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Distribution des employés par salaire");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    QChartView *chartView = new QChartView(chart);
    chartView->setRenderHint(QPainter::Antialiasing);

    return chartView;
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






