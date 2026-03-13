#ifndef JSONLOADER_H
#define JSONLOADER_H

#include <QWidget>
#include <QTableWidget>
#include "../modello_logico/articolo.h"

class JsonLoader : public QWidget {
    Q_OBJECT

private:
    QList<Articolo*> articoli;
    QString path;


public:
    explicit JsonLoader(const QString& file);
    QList<Articolo*> createArticles();
    Articolo* loadLibro(const QJsonObject& obj);
    Articolo* loadRivista(const QJsonObject& obj);
    Articolo* loadCd(const QJsonObject& obj);
    Articolo* loadDvd(const QJsonObject& obj);
    void deleteObject(const QString& title);
    void insertObject(const Articolo* article);
    void editObject(const Articolo* article, const QString& oldName);

};


#endif
