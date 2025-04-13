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
    QString filename = QFileDialog::getSaveFileName(this, tr("save pdf"), QDir::homePath(), tr("pdf files (*.pdf)"));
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

    QMessageBox::information(this, tr("pdf export"), tr("construction sites exported to pdf successfully!"));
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
        QMessageBox::warning(this, tr("Input Error"), tr("Please fill all required fields."));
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

