#include "chantier.h"

Chantier::Chantier(QSqlTableModel *model, QSqlQueryModel *displayModel,
                   QSqlTableModel *taskModel, QSqlQueryModel *taskDisplayModel, QObject *parent)
    : QObject(parent), model(model), displayModel(displayModel),
    taskModel(taskModel), taskDisplayModel(taskDisplayModel)
{
}

Chantier::~Chantier()
{
    if (chartView) {
        delete chartView;
        chartView = nullptr;
    }
}

void Chantier::create(const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData, const int &idprojet)
{
    QSqlQuery query(model->database());
    query.prepare("INSERT INTO PROJETARCHI.CHANTIERS (ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT, IDPROJET) "
                  "VALUES (chantier_seq.NEXTVAL, :name, :localisation, :description, :priority, :blueprint, :idprojet)");
    query.bindValue(":name", name.trimmed());
    query.bindValue(":localisation", localisation.trimmed());
    query.bindValue(":description", description.trimmed());
    query.bindValue(":priority", priority);
    query.bindValue(":blueprint", blueprintData, QSql::In | QSql::Binary);
    query.bindValue(":idprojet", idprojet);

    if (!query.exec()) {
        QString errorText = query.lastError().text();
        qDebug() << "failed to insert data: " << errorText;
        if (errorText.contains("ORA-02291")) {
            QMessageBox::warning(nullptr, "insertion error",
                                 "the project with this is ID doesn't exist");
        }
    } else {
        model->select();
        displayTable();
    }
}

void Chantier::displayTable()
{
    displayModel->setQuery("SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT,IDPROJET FROM PROJETARCHI.CHANTIERS");
}


void Chantier::deleteRow(int id)
{
    QSqlQuery query(model->database());
    query.prepare("DELETE FROM PROJETARCHI.CHANTIERS WHERE ID = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "failed to delete row: " << query.lastError().text();
    } else {
        model->select();
        displayTable();
    }
}

void Chantier::update(int id, const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData)
{
    QSqlQuery query(model->database());
    query.prepare("UPDATE PROJETARCHI.CHANTIERS SET NAME = :name, LOCALISATION = :localisation, "
                  "DESCRIPTION = :description, PRIORITY = :priority, BLUEPRINT = :blueprint WHERE ID = :id");
    query.bindValue(":id", id);
    query.bindValue(":name", name.trimmed());
    query.bindValue(":localisation", localisation.trimmed());
    query.bindValue(":description", description.trimmed());
    query.bindValue(":priority", priority);
    query.bindValue(":blueprint", blueprintData, QSql::In | QSql::Binary);

    if (!query.exec()) {
        qDebug() << "failed to update row: " << query.lastError().text();
    } else {
        model->select();
        displayTable();
    }
}

void Chantier::search(const QString &text)
{
    if (text.isEmpty()) {
        displayModel->setQuery("SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT, IDPROJET FROM PROJETARCHI.CHANTIERS");
    } else {
        QString queryString = QString(
                                  "SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT FROM PROJETARCHI.CHANTIERS "
                                  "WHERE UPPER(ID) LIKE '%%1%' OR UPPER(NAME) LIKE '%%1%' OR UPPER(LOCALISATION) LIKE '%%1%' OR "
                                  "UPPER(DESCRIPTION) LIKE '%%1%' OR UPPER(PRIORITY) LIKE '%%1%'").arg(text.toUpper());
        displayModel->setQuery(queryString);
    }
}

void Chantier::sortByPriority(Qt::SortOrder order)
{
    QString caseStatement;

    if (order == Qt::AscendingOrder) {
        caseStatement = "CASE UPPER(PRIORITY) "
                        "WHEN 'LOW' THEN 1 "
                        "WHEN 'MEDIUM' THEN 2 "
                        "WHEN 'HIGH' THEN 3 "
                        "ELSE 0 END";
    } else {
        caseStatement = "CASE UPPER(PRIORITY) "
                        "WHEN 'LOW' THEN 3 "
                        "WHEN 'MEDIUM' THEN 2 "
                        "WHEN 'HIGH' THEN 1 "
                        "ELSE 0 END";
    }

    QString queryString = QString(
                              "SELECT ID, NAME, LOCALISATION, DESCRIPTION, PRIORITY, BLUEPRINT, IDPROJET "
                              "FROM PROJETARCHI.CHANTIERS ORDER BY %1").arg(caseStatement);

    displayModel->setQuery(queryString);

    QSqlQuery query(model->database());
    query.prepare(queryString);
    if (!query.exec()) {
        qDebug() << "failed to sort by priority:" << query.lastError().text();
    }
}

void Chantier::generatePdf(){
    QString filename = QFileDialog::getSaveFileName(nullptr, tr("save pdf"), QDir::homePath(), tr("pdf files (*.pdf)"));
    if (filename.isEmpty()) {
        return;
    }

    if (!filename.endsWith(".pdf", Qt::CaseInsensitive)) {
        filename += ".pdf";
    }

    QTextDocument *doc = new QTextDocument;
    doc->setDocumentMargin(10);

    QTextCharFormat boldFormat;
    boldFormat.setFontWeight(QFont::Bold);

    QTextCharFormat textFormat;
    textFormat.setFontPointSize(10);

    QTextCharFormat alternateCellFormat = textFormat;
    alternateCellFormat.setBackground(QBrush(QColor("#f0f0f0")));

    QTextCursor cursor(doc);
    cursor.movePosition(QTextCursor::Start);

    QTextTableFormat tableFormat;
    tableFormat.setBorder(0);
    tableFormat.setCellPadding(5);
    tableFormat.setCellSpacing(0);
    tableFormat.setAlignment(Qt::AlignCenter);

    int rowCount = displayModel->rowCount();
    QTextTable *table = cursor.insertTable(rowCount + 1, 7, tableFormat);

    QTextTableCellFormat rowBorderFormat;
    rowBorderFormat.setBottomBorder(0.5);
    rowBorderFormat.setBottomBorderStyle(QTextFrameFormat::BorderStyle_Solid);
    rowBorderFormat.setBottomBorderBrush(QBrush(QColor("#d3d3d3")));

    QStringList headers = {"ID", "Name", "Location", "Description", "Priority", "Blueprint", "Project ID"};
    for (int col = 0; col < 7; ++col) {
        QTextTableCell headerCell = table->cellAt(0, col);
        headerCell.setFormat(rowBorderFormat);

        QTextCursor headerCellCursor = headerCell.firstCursorPosition();
        headerCellCursor.insertText(headers[col], boldFormat);
    }

    for (int row = 0; row < rowCount; ++row) {
        QTextCharFormat cellFormat = (row % 2 == 0) ? textFormat : alternateCellFormat;

        for (int col = 0; col < 5; ++col) {
            QTextTableCell cell = table->cellAt(row + 1, col);
            QTextTableCellFormat mergedFormat = rowBorderFormat;
            mergedFormat.setBackground(cellFormat.background());
            cell.setFormat(mergedFormat);

            QTextCursor cellCursor = cell.firstCursorPosition();
            QString text = displayModel->data(displayModel->index(row, col)).toString();
            cellCursor.insertText(text);
        }

        QTextTableCell blueprintCell = table->cellAt(row + 1, 5);
        QTextTableCellFormat blueprintFormat = rowBorderFormat;
        blueprintFormat.setBackground(cellFormat.background());
        blueprintCell.setFormat(blueprintFormat);

        QTextCursor blueprintCursor = blueprintCell.firstCursorPosition();
        QByteArray blueprintData = displayModel->data(displayModel->index(row, 5)).toByteArray();
        if (!blueprintData.isEmpty()) {
            QPixmap pixmap;
            if (pixmap.loadFromData(blueprintData)) {
                QPixmap scaledPixmap = pixmap.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                blueprintCursor.insertImage(scaledPixmap.toImage());
            } else {
                blueprintCursor.insertText("invalid image");
            }
        } else {
            blueprintCursor.insertText("no image");
        }

        QTextTableCell projectIdCell = table->cellAt(row + 1, 6);
        QTextTableCellFormat projectIdFormat = rowBorderFormat;
        projectIdFormat.setBackground(cellFormat.background());
        projectIdCell.setFormat(projectIdFormat);

        QTextCursor projectIdCursor = projectIdCell.firstCursorPosition();
        QString projectId = displayModel->data(displayModel->index(row, 6)).toString();
        projectIdCursor.insertText(projectId);
    }

    cursor.movePosition(QTextCursor::End);
    cursor.insertBlock();

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filename);
    printer.setPageMargins(QMarginsF(10, 10, 10, 10), QPageLayout::Millimeter);

    doc->print(&printer);

    delete doc;

    QMessageBox::information(nullptr, tr("pdf export"), tr("construction sites exported to pdf successfully!"));
};
void Chantier::createTask(int employeeId, int chantierId, const QString &taskName, const QString &status)
{
    QSqlQuery query(taskModel->database());
    query.prepare("INSERT INTO PROJETARCHI.INTERVENIR (IDEMP, IDCHANTIER, TACHE, STATUS) "
                  "VALUES (:employeeId, :chantierId, :taskName, :status)");
    query.bindValue(":employeeId", employeeId);
    query.bindValue(":chantierId", chantierId);
    query.bindValue(":taskName", taskName.trimmed());
    query.bindValue(":status", status);

    if (!query.exec()) {
        qDebug() << "failed to insert task:" << query.lastError().text();
        qDebug() << "Executed Query:" << query.lastQuery();
        qDebug() << "Bound values:" << query.boundValues();
    } else {
        taskModel->select();
        displayTasks();
    }
}

void Chantier::displayTasks()
{
    taskDisplayModel->setQuery("SELECT IDEMP, IDCHANTIER, TACHE, STATUS FROM PROJETARCHI.INTERVENIR");
}

void Chantier::deleteTask(int employeeId, int chantierId)
{
    QSqlQuery query(taskModel->database());
    query.prepare("DELETE FROM PROJETARCHI.INTERVENIR WHERE IDEMP = :employeeId AND IDCHANTIER = :chantierId");
    query.bindValue(":employeeId", employeeId);
    query.bindValue(":chantierId", chantierId);

    if (!query.exec()) {
        qDebug() << "Failed to delete task:" << query.lastError().text();
    } else {
        taskModel->select();
        displayTasks();
    }
}


void Chantier::updateTask(int &employeeId, int chantierId, const QString &taskName, const QString &status)
{
    QSqlQuery query(taskModel->database());
    query.prepare("UPDATE PROJETARCHI.INTERVENIR SET TACHE = :taskName, STATUS = :status WHERE IDEMP = :employeeId AND IDCHANTIER = :chantierId");
    query.bindValue(":employeeId", employeeId);
    query.bindValue(":chantierId", chantierId);
    query.bindValue(":taskName", taskName.trimmed());
    query.bindValue(":status", status);

    if (!query.exec()) {
        qDebug() << "failed to update task:" << query.lastError().text();
    } else {
        taskModel->select();
        displayTasks();
    }
}

void Chantier::initPieChart(QWidget *chartContainer)
{
    chartView = new QChartView(chartContainer);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *layout = new QVBoxLayout(chartContainer);
    layout->addWidget(chartView);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    chartContainer->setLayout(layout);

    chartView->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    chartView->setMinimumSize(chartContainer->size());

    updatePieChart();
}

void Chantier::updatePieChart()
{
    if (!chartView) return;

    QPieSeries *series = new QPieSeries();
    series->setLabelsVisible(true);
    series->setLabelsPosition(QPieSlice::LabelOutside);

    QSqlQuery query(model->database());
    query.prepare("SELECT PRIORITY, COUNT(*) as count FROM PROJETARCHI.CHANTIERS GROUP BY PRIORITY");
    if (!query.exec()) {
        qDebug() << "failed to load priorities" << query.lastError().text();
        return;
    }

    QMap<QString, int> priorityCounts;
    while (query.next()) {
        QString priority = query.value("PRIORITY").toString().toUpper();
        int count = query.value("count").toInt();
        priorityCounts[priority] = count;
    }

    QMap<QString, QColor> priorityColors = {
        {"LOW", QColor("#4CAF50")},
        {"MEDIUM", QColor("#FFC107")},
        {"HIGH", QColor("#F44336")}
    };

    for (auto it = priorityCounts.constBegin(); it != priorityCounts.constEnd(); ++it) {
        QString priority = it.key();
        int count = it.value();
        if (count > 0) {
            QPieSlice *slice = series->append(priority + QString(" (%1)").arg(count), count);
            slice->setLabelVisible(true);
            slice->setLabelColor(QColor("#333333"));
            slice->setLabelFont(QFont("Arial", 10));
            if (priorityColors.contains(priority)) {
                slice->setColor(priorityColors[priority]);
            }
        }
    }

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Construction Sites by Priority");
    chart->setTitleBrush(QBrush(QColor("#FFB43E")));
    chart->setTitleFont(QFont("Arial", 14, QFont::Bold));
    chart->setBackgroundBrush(QBrush(QColor("#f5f5f5")));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->legend()->setFont(QFont("Arial", 10));

    if (series->count() == 0) {
        QPieSlice *slice = series->append("No Data", 1);
        slice->setColor(QColor("#d3d3d3"));
        slice->setLabelVisible(false);
    }

    chart->setMargins(QMargins(5, 5, 5, 5));
    chart->layout()->setContentsMargins(0, 0, 0, 0);

    chartView->setChart(chart);
    chartView->setRenderHint(QPainter::Antialiasing);
}
