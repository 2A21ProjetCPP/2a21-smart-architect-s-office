#ifndef GCLIENT_H
#define GCLIENT_H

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

    void on_pushbutton_update_clicked();

    void on_pushbutton_delete_clicked();

    void on_tabc_activated(const QModelIndex &index);

private:
    Ui::MainWindow *ui;
    Clients c;
};
#endif // GCLIENT_H
