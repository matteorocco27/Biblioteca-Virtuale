#ifndef MODIFICA_H
#define MODIFICA_H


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

#include <QMainWindow>

class Modifica : public QMainWindow
{
    Q_OBJECT
public:
    explicit Modifica(QStackedWidget *windowsStack, const Articolo* oldArticle, const QString& oldTitle, QWidget *parent = nullptr);
    ~Modifica();
    Articolo* returnArticle();
    QString getOldName() const;
    bool getSaved() const;

private:
    QStackedWidget *stack;
    bool saved;
    const Articolo* oldArticolo;
    QString oldTitolo;
    QWidget *interfaccia;
    QWidget *toolbar;
    QPushButton *indietro;
    QWidget *azioni;
    QWidget *form;
    QVBoxLayout *formLayout;
    QPushButton *annulla;
    QPushButton *salva;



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

public slots:
    void saveEditObject();
    void goBack();
    void selectImage();


signals:
    void objectSaved();
};

#endif // MODIFICA_H
