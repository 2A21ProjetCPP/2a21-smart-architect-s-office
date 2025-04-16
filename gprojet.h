#ifndef GPROJET_H
#define GPROJET_H

#include "projet.h"
#include <QMainWindow>
#include <QDate>
#include <QTableWidgetItem>
#include <QSqlTableModel>
#include <QPushButton>
#include <QAudioSource>  // Updated to QAudioSource
#include <QBuffer>
#include <QMediaDevices>
#include <QAudioDevice>
#include <QTextToSpeech>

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
    int selectedRow = -1;

    // Slot for the table row selection and double click events
    void onRowDoubleClicked(const QModelIndex &index);
    void onTableRowSelected(int row, int column);

    // Constructor and Destructor
    GProjet(QWidget *parent = nullptr);
    ~GProjet();

    // UI Elements and Model
    Ui::projet *ui;
    QSqlTableModel *model;

public slots:
    void generatepdf();

private slots:
    // Various button actions and events
    void on_add_clicked(); // Slot for the add button
    void on_ref_clicked();
    void on_up_clicked();
    void trierParId();
    void rechercherProjet();
    void afficherStatistiques();
    void envoyerParEmail();
    // Audio and Speech processing slots
    void on_voice_clicked();
    void processAudioBuffer();

private:
    // Private Members
    QAudioSource* audioInput = nullptr;  // Updated to QAudioSource
    QBuffer* audioBuffer = nullptr;
    QTextToSpeech* speech = nullptr;  // Initialized in constructor

    // Methods for audio recording and speech recognition
    void startRecording();
    void stopRecording();
    QString recognizeSpeech(const QByteArray &audioData);
};

#endif // GPROJET_H
