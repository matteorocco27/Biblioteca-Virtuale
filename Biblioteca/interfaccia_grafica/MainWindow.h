#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QListWidget>
#include <QPushButton>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QStackedWidget>

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QStackedWidget *windowsStack,  QWidget *parent = nullptr);
    QPushButton *getButton();

private:
    QStackedWidget *stack;
    QPushButton *quit;
    QLabel *welcomeLabel;
    QPushButton *openButton;

public slots:
    void goToLibrary();


};

#endif // MAINWINDOW_H
