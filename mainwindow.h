#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "fournisseurs.h"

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

private:
    Fournisseurs f;
    Ui::MainWindow *ui;
};
#endif // MAINWINDOW_H
