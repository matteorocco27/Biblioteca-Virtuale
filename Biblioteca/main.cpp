#include <QApplication>
#include "interfaccia_grafica/MainWindow.h"
#include "interfaccia_grafica/Biblioteca.h"
#include <QFile>
#include <QStackedWidget>
#include <QTimer>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    QFile file("style.qss");
    if (file.open(QFile::ReadOnly)) {
        QString styleSheet = QLatin1String(file.readAll());
        app.setStyleSheet(styleSheet);
        file.close();
    } else {
        qDebug() << "Impossibile aprire il file QSS";
    }

    QStackedWidget windowsStack;
    windowsStack.resize(1366,768);
    MainWindow *mainWindow = new MainWindow(&windowsStack);

    Biblioteca *biblioteca = new Biblioteca(&windowsStack);   

    QObject::connect(mainWindow->getButton(), &QPushButton::clicked, biblioteca, &Biblioteca::chooseJson);

    windowsStack.addWidget(mainWindow);
    windowsStack.addWidget(biblioteca);
    windowsStack.setCurrentWidget(mainWindow);
    windowsStack.setWindowTitle("Benvenuto");

    /*QTimer *timer = new QTimer();
    QObject::connect(timer, &QTimer::timeout, [&windowsStack]() {
        qDebug() << "Numero di widget nello stack:" << windowsStack.count();
    });
    timer->start(1000); // Ogni secondo*/

    windowsStack.show();

    return app.exec();
}
