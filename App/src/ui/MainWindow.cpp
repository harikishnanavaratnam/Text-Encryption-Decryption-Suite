#include "MainWindow.h"
#include "ui_MainWindow.h"
#include "../core/CipherManager.h"
#include <QMessageBox>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QInputDialog>
#include <cctype>
#include <set>
#include <cstdlib>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->cipherComboBox->addItem("Caesar");
    ui->cipherComboBox->addItem("Atbash");
    ui->cipherComboBox->addItem("Vigenere");
    ui->cipherComboBox->addItem("Simple Substitution");
    ui->cipherComboBox->addItem("Columnar Transposition");
    ui->cipherComboBox->addItem("Simple XOR");
    ui->cipherComboBox->addItem("Rail Fence");
    ui->cipherComboBox->addItem("Affine");
    
    connect(ui->cipherComboBox, QOverload<const QString &>::of(&QComboBox::currentTextChanged),
            this, &MainWindow::on_cipherComboBox_currentTextChanged);
    
    connect(ui->substitutionTableButton, &QPushButton::clicked,
            this, &MainWindow::showSubstitutionTableDialog);
    
    updateUIForCipher("Caesar");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::updateUIForCipher(const QString &cipherName)
{
    ui->substitutionTableButton->setVisible(false);
    ui->saveSubstButton->setVisible(false);
    ui->loadSubstButton->setVisible(false);
    
    ui->saveKeyButton->setVisible(true);
    ui->loadKeyButton->setVisible(true);
    
    if (cipherName == "Atbash") {
        ui->keyLineEdit->setEnabled(false);
        ui->keyLineEdit->setPlaceholderText("No key needed for Atbash cipher");
        ui->keyLineEdit->clear();
    } else if (cipherName == "Simple Substitution") {
        ui->keyLineEdit->setEnabled(true);
        ui->keyLineEdit->setPlaceholderText("Enter 26-letter substitution table or use button below");
        ui->substitutionTableButton->setVisible(true);
        ui->saveSubstButton->setVisible(true);
        ui->loadSubstButton->setVisible(true);
        ui->saveKeyButton->setVisible(false);
        ui->loadKeyButton->setVisible(false);
    } else {
        ui->keyLineEdit->setEnabled(true);
        ui->keyLineEdit->setPlaceholderText("Enter key");
    }
}

void MainWindow::showSubstitutionTableDialog()
{
    QString currentKey = ui->keyLineEdit->text();
    QString example = "Example: QWERTYUIOPASDFGHJKLZXCVBNM (maps A→Q, B→W, C→E, etc.)";
    QString newKey = QInputDialog::getText(this, "Substitution Table",
                                          "Enter 26-letter substitution table (A-Z):\n" + example,
                                          QLineEdit::Normal, currentKey);
    if (!newKey.isEmpty()) {
        std::string k;
        for (QChar c : newKey) {
            if (c.isLetter()) k += c.toUpper().toLatin1();
        }
        if (k.size() != 26) {
            QMessageBox::warning(this, "Error", 
                "Substitution table must be exactly 26 letters.\n\n"
                "Example: QWERTYUIOPASDFGHJKLZXCVBNM\n"
                "This maps: A→Q, B→W, C→E, D→R, E→T, F→Y, etc.");
            return;
        }
        std::set<char> unique(k.begin(), k.end());
        if (unique.size() != 26) {
            QMessageBox::warning(this, "Error", 
                "Substitution table must have unique letters.\n\n"
                "Each letter A-Z must appear exactly once.\n"
                "Example: QWERTYUIOPASDFGHJKLZXCVBNM");
            return;
        }
        ui->keyLineEdit->setText(newKey);
    }
}

void MainWindow::on_cipherComboBox_currentTextChanged(const QString &text)
{
    updateUIForCipher(text);
}

void MainWindow::on_encryptButton_clicked()
{
    std::string cipherName = ui->cipherComboBox->currentText().toStdString();
    std::string text = ui->inputTextEdit->toPlainText().toStdString();
    std::string key = ui->keyLineEdit->text().toStdString();
    
    if (cipherName == "Atbash") {
        key = "";
    } else if (cipherName == "Caesar") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Caesar cipher requires a numeric key.");
            return;
        }
    } else if (cipherName == "Vigenere") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Vigenere cipher requires a keyword.");
            return;
        }
        for (char c : key) {
            if (!isalpha(c)) {
                QMessageBox::warning(this, "Error", "Vigenere key must be alphabetic.");
                return;
            }
        }
    } else if (cipherName == "Simple Substitution") {
        std::string k;
        for (char c : key) if (isalpha(c)) k += toupper(c);
        if (k.size() != 26) {
            QMessageBox::warning(this, "Error", "Substitution key must be 26 unique letters.");
            return;
        }
        std::set<char> unique(k.begin(), k.end());
        if (unique.size() != 26) {
            QMessageBox::warning(this, "Error", "Substitution key must have unique letters.");
            return;
        }
    } else if (cipherName == "Columnar Transposition") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Columnar Transposition cipher requires a non-empty key.");
            return;
        }
        std::set<char> unique(key.begin(), key.end());
        if (unique.size() != key.size()) {
            QMessageBox::warning(this, "Error", "Columnar Transposition key must have unique characters.");
            return;
        }
    } else if (cipherName == "Simple XOR") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "XOR cipher requires a key (single char or 0-255 integer).");
            return;
        }
        if (!(key.size() == 1 || (key.find_first_not_of("0123456789") == std::string::npos && std::stoi(key) >= 0 && std::stoi(key) <= 255))) {
            QMessageBox::warning(this, "Error", "XOR key must be a single character or integer 0-255.");
            return;
        }
    } else if (cipherName == "Rail Fence") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Rail Fence cipher requires a positive integer key.");
            return;
        }
        if (!isdigit(key[0]) || std::stoi(key) <= 0) {
            QMessageBox::warning(this, "Error", "Rail Fence key must be a positive integer.");
            return;
        }
    } else if (cipherName == "Affine") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Affine cipher requires a key in format 'a,b' where a and b are integers and a is coprime with 26.");
            return;
        }
        std::string a_str, b_str;
        size_t comma_pos = key.find(',');
        if (comma_pos == std::string::npos) {
            QMessageBox::warning(this, "Error", "Affine key must be in format 'a,b'.");
            return;
        }
        a_str = key.substr(0, comma_pos);
        b_str = key.substr(comma_pos + 1);

        if (a_str.empty() || b_str.empty()) {
            QMessageBox::warning(this, "Error", "Affine key must be in format 'a,b'.");
            return;
        }

        int a = std::stoi(a_str);
        int b = std::stoi(b_str);

        if (a <= 0 || a >= 26) {
            QMessageBox::warning(this, "Error", "Affine key 'a' must be a positive integer less than 26 and coprime with 26.");
            return;
        }
        if (b < 0 || b >= 26) {
            QMessageBox::warning(this, "Error", "Affine key 'b' must be an integer between 0 and 25.");
            return;
        }
    }
    
    auto cipher = CipherManager::createCipher(cipherName);
    if (!cipher) {
        QMessageBox::warning(this, "Error", "Cipher not implemented.");
        return;
    }
    try {
        std::string result = cipher->encrypt(text, key);
        ui->outputTextEdit->setPlainText(QString::fromStdString(result));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Error", e.what());
    }
}

void MainWindow::on_decryptButton_clicked()
{
    std::string cipherName = ui->cipherComboBox->currentText().toStdString();
    std::string text = ui->inputTextEdit->toPlainText().toStdString();
    std::string key = ui->keyLineEdit->text().toStdString();
    
    if (cipherName == "Atbash") {
        key = "";
    } else if (cipherName == "Caesar") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Caesar cipher requires a numeric key.");
            return;
        }
    } else if (cipherName == "Vigenere") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Vigenere cipher requires a keyword.");
            return;
        }
        for (char c : key) {
            if (!isalpha(c)) {
                QMessageBox::warning(this, "Error", "Vigenere key must be alphabetic.");
                return;
            }
        }
    } else if (cipherName == "Simple Substitution") {
        std::string k;
        for (char c : key) if (isalpha(c)) k += toupper(c);
        if (k.size() != 26) {
            QMessageBox::warning(this, "Error", "Substitution key must be 26 unique letters.");
            return;
        }
        std::set<char> unique(k.begin(), k.end());
        if (unique.size() != 26) {
            QMessageBox::warning(this, "Error", "Substitution key must have unique letters.");
            return;
        }
    } else if (cipherName == "Columnar Transposition") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Columnar Transposition cipher requires a non-empty key.");
            return;
        }
        std::set<char> unique(key.begin(), key.end());
        if (unique.size() != key.size()) {
            QMessageBox::warning(this, "Error", "Columnar Transposition key must have unique characters.");
            return;
        }
    } else if (cipherName == "Simple XOR") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "XOR cipher requires a key (single char or 0-255 integer).");
            return;
        }
        if (!(key.size() == 1 || (key.find_first_not_of("0123456789") == std::string::npos && std::stoi(key) >= 0 && std::stoi(key) <= 255))) {
            QMessageBox::warning(this, "Error", "XOR key must be a single character or integer 0-255.");
            return;
        }
    } else if (cipherName == "Rail Fence") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Rail Fence cipher requires a positive integer key.");
            return;
        }
        if (!isdigit(key[0]) || std::stoi(key) <= 0) {
            QMessageBox::warning(this, "Error", "Rail Fence key must be a positive integer.");
            return;
        }
    } else if (cipherName == "Affine") {
        if (key.empty()) {
            QMessageBox::warning(this, "Error", "Affine cipher requires a key in format 'a,b' where a and b are integers and a is coprime with 26.");
            return;
        }
        std::string a_str, b_str;
        size_t comma_pos = key.find(',');
        if (comma_pos == std::string::npos) {
            QMessageBox::warning(this, "Error", "Affine key must be in format 'a,b'.");
            return;
        }
        a_str = key.substr(0, comma_pos);
        b_str = key.substr(comma_pos + 1);

        if (a_str.empty() || b_str.empty()) {
            QMessageBox::warning(this, "Error", "Affine key must be in format 'a,b'.");
            return;
        }

        int a = std::stoi(a_str);
        int b = std::stoi(b_str);

        if (a <= 0 || a >= 26) {
            QMessageBox::warning(this, "Error", "Affine key 'a' must be a positive integer less than 26 and coprime with 26.");
            return;
        }
        if (b < 0 || b >= 26) {
            QMessageBox::warning(this, "Error", "Affine key 'b' must be an integer between 0 and 25.");
            return;
        }
    }
    
    auto cipher = CipherManager::createCipher(cipherName);
    if (!cipher) {
        QMessageBox::warning(this, "Error", "Cipher not implemented.");
        return;
    }
    try {
        std::string result = cipher->decrypt(text, key);
        ui->outputTextEdit->setPlainText(QString::fromStdString(result));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "Error", e.what());
    }
}

void MainWindow::on_savePlaintextButton_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Plaintext", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for writing.");
        return;
    }
    QTextStream out(&file);
    out << ui->inputTextEdit->toPlainText();
}

void MainWindow::on_loadPlaintextButton_clicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Plaintext", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for reading.");
        return;
    }
    QTextStream in(&file);
    ui->inputTextEdit->setPlainText(in.readAll());
}

void MainWindow::on_saveCiphertextButton_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Ciphertext", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for writing.");
        return;
    }
    QTextStream out(&file);
    out << ui->outputTextEdit->toPlainText();
}

void MainWindow::on_saveSubstButton_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Substitution Table", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for writing.");
        return;
    }
    QTextStream out(&file);
    out << ui->keyLineEdit->text();
}

void MainWindow::on_loadSubstButton_clicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Substitution Table", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for reading.");
        return;
    }
    QTextStream in(&file);
    ui->keyLineEdit->setText(in.readAll().trimmed());
}

void MainWindow::on_saveKeyButton_clicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save Key", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for writing.");
        return;
    }
    QTextStream out(&file);
    out << ui->keyLineEdit->text();
}

void MainWindow::on_loadKeyButton_clicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Load Key", "", "Text Files (*.txt);;All Files (*)");
    if (fileName.isEmpty()) return;
    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file for reading.");
        return;
    }
    QTextStream in(&file);
    ui->keyLineEdit->setText(in.readAll().trimmed());
} 