#ifndef GCHANTIER_H
#define GCHANTIER_H

#include <QMainWindow>
#include <QFileDialog>
#include <QPixmap>
#include <QSqlTableModel>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QProcess>
#include <Qt3DCore/QEntity>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QPointLight>
#include <Qt3DRender/QMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/Qt3DWindow>
#include<Qt3DExtras/QOrbitCameraController>
#include "connexion.h"
#include "chantier.h"
#include "arduino.h"

QT_BEGIN_NAMESPACE
namespace Ui { class Gchantier; }
QT_END_NAMESPACE

class Gchantier : public QMainWindow
{
    Q_OBJECT

public:
    Gchantier(QWidget *parent = nullptr);
    ~Gchantier();

private slots:
    void on_addImage_clicked();
    void on_confirmButton_clicked();
    void on_leSearch_textChanged(const QString &text);
    void on_chantierTable_doubleClicked(const QModelIndex &index);
    void on_chantierTable_clicked(const QModelIndex &index);
    void on_cancelButton_clicked();
    void on_sortButton_clicked();
    void on_pdfButton_clicked();
    void on_AddTask_clicked();
    void on_ConfirmTask_clicked();
    void on_todoTable_doubleClicked(const QModelIndex &index);
    void on_addPromptImage_clicked();
    void on_pushButton_10_clicked();
    void on_pushButton_11_clicked();
    void on_GenerateButton_clicked();

    void on_testID_clicked();

private:
    Ui::Gchantier *ui;
    Chantier *chantier;
    QSqlTableModel *model;
    QSqlQueryModel *displayModel;
    QSqlTableModel *todoSqlModel;
    QSqlQueryModel *todoDisplayModel;
    QString blueprintPath;
    Connection *connection;
    bool isUpdateMode;
    int updateId;
    int selectedChantierId;
    bool isTaskUpdateMode;
    int taskUpdateId;
    QString promptImagePath;
    Qt3DExtras::Qt3DWindow *view;
    QWidget *container;
    Qt3DCore::QEntity *rootEntity;
    Qt3DRender::QMesh *mesh;
    Arduino arduino;
};

#endif // GCHANTIER_H
