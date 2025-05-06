#ifndef GFOURNISSEUR_H
#define GFOURNISSEUR_H

#include <QMainWindow>
#include "fournisseurs.h"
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
    void on_push_Button_add_clicked();

    void on_pushButton_c_2_clicked();

    void on_pushButton_c_clicked();

    void on_tabf_activated(const QModelIndex &index);

    void on_pushButton_16_clicked();

    void on_pushButton_17_clicked();

    void on_lineEdit_8_textChanged(const QString &arg1);

    void on_comboBox_currentIndexChanged(int index);

    void on_push_Button_add_2_clicked();

    void on_push_Button_add_3_clicked();

    void on_push_Button_add_4_clicked();

    void on_searchAndDisplayOnLCDButton_clicked();

private:
    Fournisseurs f;
    Ui::MainWindow *ui;
    Arduino A;
};
#endif // GFOURNISSEUR_H
