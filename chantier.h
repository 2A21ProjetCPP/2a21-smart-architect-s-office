#ifndef CHANTIER_H
#define CHANTIER_H

#include <QObject>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QString>
#include <QtSql>
#include <QStyledItemDelegate>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QChart>
#include <qboxlayout.h>
#include <QGraphicsLayout>
#include <QMessageBox>
#include <QPdfWriter>
#include <QPainter>
#include <QPrinter>
#include <QTextDocument>
#include <QFile>
#include <QStandardItemModel>
#include <QTextTable>
#include <QLabel>
#include <QFileDialog>

class Chantier : public QObject
{
    Q_OBJECT

public:
    int id, ProjectID;
    QString name, localisation, description, blueprint, priority;
    QSqlTableModel *model;
    QSqlQueryModel *displayModel;
    QSqlTableModel *taskModel;
    QSqlQueryModel *taskDisplayModel;
    QChartView *chartView;

public:
    explicit Chantier(QSqlTableModel *model, QSqlQueryModel *displayModel,
                      QSqlTableModel *taskModel, QSqlQueryModel *taskDisplayModel, QObject *parent = nullptr);
    ~Chantier();
    int getId() { return id; }
    int getProjectID() { return ProjectID; }
    QString getName() { return name; }
    QString getLocalisation() { return localisation; }
    QString getDescription() { return description; }
    QString getBlueprint() { return blueprint; }
    QString getPriority() { return priority; }
    void setId(int newId) { id = newId; }
    void setProjectID(int newProjectID) { ProjectID = newProjectID; }
    void setName(QString newName) { name = newName; }
    void setLocalisation(QString newLocalisation) { localisation = newLocalisation; }
    void setDescription(QString newDescription) { description = newDescription; }
    void setBlueprint(QString newBlueprint) { blueprint = newBlueprint; }
    void setPriority(QString newPriority) { priority = newPriority; }
    QPixmap getBlueprintPixmap(const QModelIndex &index) const;
    void initPieChart(QWidget *chartContainer);
    void updatePieChart();
    QSqlTableModel* displayTable();

    class ImageDelegate : public QStyledItemDelegate {
    public:
        ImageDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}

        void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override {
            if (index.column() == 5) {
                QVariant data = index.data(Qt::DisplayRole);
                if (data.canConvert<QByteArray>()) {
                    QByteArray blobData = data.toByteArray();
                    if (!blobData.isEmpty()) {
                        QPixmap pixmap;
                        if (pixmap.loadFromData(blobData)) {
                            QPixmap scaledPixmap = pixmap.scaled(300, 300, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                            painter->drawPixmap(option.rect, scaledPixmap);
                            return;
                        }
                    }
                }
                painter->drawText(option.rect, Qt::AlignCenter, "No Image");
            } else {
                QStyledItemDelegate::paint(painter, option, index);
            }
        }

        QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override {
            if (index.column() == 5) {
                return QSize(300, 300);
            }
            return QStyledItemDelegate::sizeHint(option, index);
        }
    };

public slots:
    void create(const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData, const int &idprojet);

    void search(const QString &text);
    void deleteRow(int id);
    void update(int id, const QString &name, const QString &localisation, const QString &description, const QString &priority, const QByteArray &blueprintData);
    void sortByPriority(Qt::SortOrder order);
    void generatePdf();

    void createTask(int employeeId, int chantierId, const QString &taskName, const QString &status);
    void displayTasks();
    void deleteTask(int employeeId, int chantierId);
    void updateTask(int &employeeId, int chantierId, const QString &taskName, const QString &status);
};

#endif // CHANTIER_H
