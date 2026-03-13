#ifndef BIBLIOTECA_H
#define BIBLIOTECA_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QStackedWidget>
#include <QScrollArea>
#include <QComboBox>
#include <QLineEdit>
#include "VisitorWidget.h"
#include "interfaccia_grafica/Inserimento.h"
#include "interfaccia_grafica/Modifica.h"
#include "../modello_logico/articolo.h"
#include "../json/JsonLoader.h"

class Biblioteca : public QMainWindow {
    Q_OBJECT

public:
    explicit Biblioteca(QStackedWidget *windowsStack,  QWidget *parent = nullptr);

    void createView();
    void selectWidget(QWidget *widget);
    bool deleteConfirm(QWidget *parent);



private:
    Inserimento *inserimento;
    Modifica *modifica;
    Articolo* articolo;

    QStackedWidget *stack;
    QString path;
    QWidget *interfaccia;
    QWidget *toolbar;
    QWidget *azioni;
    QPushButton *indietro;
    QComboBox *ordinaper;
    QLineEdit *cerca;
    QPushButton *carica;
    QComboBox *nuovo;
    QPushButton *edit;
    QPushButton *elimina;
    QList<Articolo*> biblioteca;
    JsonLoader *fileArticoli = nullptr;
    QList<Articolo*> articoli;
    QWidget *selectedWidget = nullptr;
    QScrollArea *scrollArea;
    QWidget *scrollWidget;
    QGridLayout *layoutScroll;

public slots:
    void chooseJson();
    void toHomePage();
    void deleteSelectedWidget();
    void newArticle();
    void updateArea();
    void editArticle();
    void saveNewArticle();
    void saveEditArticle();




protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
};

#endif // BIBLIOTECA_H
