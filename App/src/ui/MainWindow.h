#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
    void on_encryptButton_clicked();
    void on_decryptButton_clicked();
    void on_savePlaintextButton_clicked();
    void on_loadPlaintextButton_clicked();
    void on_saveCiphertextButton_clicked();
    void on_saveSubstButton_clicked();
    void on_loadSubstButton_clicked();
    void on_saveKeyButton_clicked();
    void on_loadKeyButton_clicked();
    void on_cipherComboBox_currentTextChanged(const QString &text);

private:
    void updateUIForCipher(const QString &cipherName);
    void showSubstitutionTableDialog();
    Ui::MainWindow *ui;
};

#endif // MAINWINDOW_H 