#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "clients.h"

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

    void on_pushbutton_CANCEL_clicked();

    void on_pushbutton_CANCEL_2_clicked();

    void on_tabc_activated(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    Clients c;
};
#endif // MAINWINDOW_H
