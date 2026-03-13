#ifndef INSERIMENTO_H
#define INSERIMENTO_H

#include "../modello_logico/articolo.h"
#include <QWidget>
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QStackedWidget>
#include <QScrollArea>
#include <QComboBox>
#include <QTextEdit>
#include <QLineEdit>

class Inserimento: public QMainWindow {
    Q_OBJECT

public:
    explicit Inserimento(QStackedWidget *windowsStack, const QString& className, QWidget *parent = nullptr);
    ~Inserimento();
    Articolo* returnArticle();
    bool getSaved() const;

private:
    QStackedWidget *stack;
    QString nomeClasse;
    QWidget *interfaccia;
    QWidget *toolbar;
    QPushButton *indietro;
    QWidget *azioni;
    QWidget *form;
    QVBoxLayout *formLayout;
    QPushButton *annulla;
    QPushButton *salva;

    bool saved;

    QLabel *percorso;
    QLineEdit *titolo;
    QLineEdit *autore;
    QLineEdit *anno;
    QLineEdit *prezzo;
    QLineEdit *editore;
    QLineEdit *volumi;
    QComboBox *digitale;
    QComboBox *categoria;
    QLineEdit *numero;
    QComboBox *frequenza;
    QLineEdit *durata;
    QLineEdit *tracce;
    QLineEdit *casa;
    QLineEdit *regista;
    QLineEdit *protagonista;
    QComboBox *genere;
    QString path;

    bool checkFields();

signals:
    void objectSaved();

public slots:
    void saveNewObject();
    void goBack();
    void selectImage();

};

#endif // INSERIMENTO_H
