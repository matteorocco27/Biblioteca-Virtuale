#include "MainWindow.h"
#include <QApplication>


MainWindow::MainWindow(QStackedWidget *windowsStack, QWidget *parent): QMainWindow(parent), stack(windowsStack) {
    stack->setWindowTitle("Benvenuto");
    this->setObjectName("Benvenuto");



    this->setStyleSheet("QMainWindow{background-image: url(:/IMG/biblioteca.png); background-position: center;}");



    QWidget *mainWidget = new QWidget(this);
    setCentralWidget(mainWidget);
    QVBoxLayout *layout = new QVBoxLayout();
    mainWidget->setLayout(layout);


    quit = new QPushButton("Esci", this);
    quit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    quit->setStyleSheet("QPushButton {color:red; font: bold; font-size: 13pt; background-color: orange; "
                        "border-style: outset; border-width: 2px; border-radius: 8px; border-color: beige; min-width: 5em; padding: 3px; }");


    layout->addWidget(quit);

    QVBoxLayout *centerLayout = new QVBoxLayout();
    centerLayout->setAlignment(Qt::AlignCenter);

    layout->addLayout(centerLayout);

    welcomeLabel = new QLabel("Benvenut* nel Sistema di gestione bibliotecario!", this);
    welcomeLabel->setWordWrap(true);
    welcomeLabel->setStyleSheet("QLabel {color:orange}" "QLabel {font-weight:bold}" "QLabel {font-size:50pt}");
    welcomeLabel->setAlignment(Qt::AlignCenter);

    openButton = new QPushButton("Vai al catalogo", this);
    openButton->setStyleSheet("QPushButton {color:orange; font-size:15pt; font: bold; background-color: #323232; }");

    centerLayout->addWidget(welcomeLabel);
    centerLayout->setSpacing(100);
    centerLayout->addWidget(openButton);
    connect(openButton, &QPushButton::clicked, this, &MainWindow::goToLibrary);
    connect(quit, &QPushButton::clicked, this, &QApplication::quit);
}

void MainWindow::goToLibrary() {
    stack->setCurrentIndex(1);
    stack->setWindowTitle("Catalogo");
}

QPushButton* MainWindow::getButton() {
    return openButton;
}
