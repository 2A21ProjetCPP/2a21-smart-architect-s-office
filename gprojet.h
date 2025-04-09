#ifndef GPROJET_H
#define GPROJET_H
#include "projet.h"
#include <QMainWindow>
#include <QDate>
#include <QTableWidgetItem>
#include <QSqlTableModel>
#include <QPushButton>
#include <QAudioInput>
#include <QBuffer>

QT_BEGIN_NAMESPACE
namespace Ui {
class GProjet;
}
QT_END_NAMESPACE

class GProjet : public QMainWindow
{
    Q_OBJECT

public:
    Projet P;
    int selectedRow=-1;
    void onRowDoubleClicked(const QModelIndex &index);
    void onTableRowSelected(int row, int column);
    GProjet(QWidget *parent = nullptr);
    Ui::projet *ui;
    QSqlTableModel *model;
    ~GProjet();
public slots:
    void generatepdf();
private slots:
    void on_add_clicked(); // Slot for the add button
    void showMailPage();   // Slot to show the mail page
    void on_ref_clicked();
    void on_up_clicked();
   void trierParId();
    void rechercherProjet();
    void afficherStatistiques();
    void envoyerParEmail();

  //  void onVoiceButtonClicked();
  //  void processAudioBuffer();

/*private:
    QPushButton *voiceButton;
    QAudioInput *audioInput;
    QBuffer *audioBuffer;
    void fillProjectFields(const QString &text);

*/
};

#endif // PROJET_H
