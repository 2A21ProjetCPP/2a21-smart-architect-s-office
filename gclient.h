#ifndef GCLIENT_H
#define GCLIENT_H

#include <QMainWindow>
#include "clients.h"
#include "smssender.h"

#include "arduino.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_ajouter_clicked();

    void on_pushbutton_update_clicked();

    void on_pushbutton_delete_clicked();

    void on_tabc_activated(const QModelIndex &index);

    void on_lineEdit_6_textChanged(const QString &arg1);

    void on_pushButton_10_clicked();

    void on_STAT_clicked();

    void on_comboBox_currentIndexChanged(int index);

    void on_pushButton_TRI1_2_clicked();
    void chargerListeProjets();

    void verifierEtAfficherRessourcesEpuisees();

    void on_pushButton_verifRessources_clicked();

private:
    Ui::MainWindow *ui;
    Clients c;
    SmsSender sender;
    QByteArray data; // variable contenant les données reçues

    Arduino A; // objet temporaire
};
#endif // GCLIENT_H
