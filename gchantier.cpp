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

    chantier = new Chantier(model, displayModel, this);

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

    /*todoModel = new QSqlTableModel(this);
    todoModel->setTable("PROJETARCHI.");
    todoModel->setEditStrategy(QSqlTableModel::OnManualSubmit);
    todoModel->select();

    todoModel->setHeaderData(0, Qt::Horizontal, "EMPLOYEE ID");
    todoModel->setHeaderData(1, Qt::Horizontal, "PLANNED");
    todoModel->setHeaderData(2, Qt::Horizontal, "IN PROGRESS");
    todoModel->setHeaderData(3, Qt::Horizontal, "DONE"); when your time comes*/

    todoModel = new QStandardItemModel(this);
    todoModel->setColumnCount(4);
    todoModel->setHorizontalHeaderLabels({"EMPLOYEE ID", "PLANNED", "IN PROGRESS", "DONE"});;

    ui->todoTable->setModel(todoModel);
    ui->todoTable->horizontalHeader()->setStretchLastSection(true);
    ui->todoTable->verticalHeader()->setVisible(false);
    ui->todoTable->setSortingEnabled(false);
    ui->todoTable->horizontalHeader()->setSectionsClickable(true);
    ui->todoTable->horizontalHeader()->setSortIndicatorShown(true);

    connect(ui->addImage, &QPushButton::clicked, this, &Gchantier::on_addImage_clicked);
    connect(ui->confirmButton, &QPushButton::clicked, this, &Gchantier::on_confirmButton_clicked);
    connect(ui->leSearch, &QLineEdit::textChanged, this, &Gchantier::on_leSearch_textChanged);
    connect(ui->chantierTable, &QTableView::doubleClicked, this, &Gchantier::on_chantierTable_doubleClicked);
    connect(ui->pdfButton, &QPushButton::clicked, this, &Gchantier::on_pdfButton_clicked);

    isUpdateMode = false;
    updateId = -1;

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

    if (todoModel) {
        todoModel->clear();
        delete todoModel;
        todoModel = nullptr;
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
    }
}

void Gchantier::on_chantierTable_clicked(const QModelIndex &index)
{
    isUpdateMode = true;
    ui->groupBox->setTitle("Update ConstructionSite");

    updateId = displayModel->data(displayModel->index(index.row(), 0)).toInt();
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

void Gchantier::on_leSearch_textChanged(const QString &text){chantier->search(text);}

void Gchantier::on_sortButton_clicked()
{
    static Qt::SortOrder sortOrder = Qt::AscendingOrder;
    sortOrder = (sortOrder == Qt::AscendingOrder) ? Qt::DescendingOrder : Qt::AscendingOrder;
    chantier->sortByPriority(sortOrder);
    ui->chantierTable->horizontalHeader()->setSortIndicator(4, sortOrder);
}

void Gchantier::on_pdfButton_clicked()
{
    QString filename = QFileDialog::getSaveFileName(this, tr("Save PDF"), QDir::homePath(), tr("PDF Files (*.pdf)"));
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
                blueprintCursor.insertText("Invalid Image");
            }
        } else {
            blueprintCursor.insertText("No Image");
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

    QMessageBox::information(this, tr("PDF Export"), tr("Construction sites exported to PDF successfully!"));
}
