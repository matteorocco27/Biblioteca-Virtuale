#include "JsonLoader.h"
#include <QVBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDir>

#include "../modello_logico/articolo.h"
#include "../modello_logico/libro.h"
#include "../modello_logico/rivista.h"
#include "../modello_logico/cd.h"
#include "../modello_logico/dvd.h"

JsonLoader::JsonLoader(const QString& file) : path(file) {

}

QList<Articolo*> JsonLoader::createArticles() {
    QList<Articolo*> listaArticoli;
    QFile file(path);

    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("Couldn't open file for reading!");
        return listaArticoli;
    }

    QByteArray jsonData = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    if (!doc.isArray()) {
        qWarning("Invalid JSON format!");
        return listaArticoli;
    }

    //qDebug() << "Array JSON caricato, numero di elementi:" << doc.array().size();

    QJsonArray jsonArray = doc.array();

    for (int i = 0; i < jsonArray.size(); ++i) {
        QJsonObject obj = jsonArray[i].toObject();

        QString classe = obj["classe"].toString();

        Articolo *articolo = nullptr;
        if(classe == "Libro") {
            articolo = loadLibro(obj);
        }
        else if(classe == "Rivista") {
            articolo = loadRivista(obj);
        }
        else if(classe == "Cd") {
            articolo = loadCd(obj);
        }
        else if(classe == "Dvd") {
            articolo = loadDvd(obj);
        }
        if(articolo)
            listaArticoli.append(articolo);
        else
            qWarning() << "Classe sconosciuta";
    }

    articoli = listaArticoli;
    return listaArticoli;

}

void JsonLoader::deleteObject(const QString& title) {


    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("Couldn't open file for reading!");
        return;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    QJsonArray jsonArray = doc.array();

    for(int i = 0; i < jsonArray.size(); ++i) {
        QJsonObject obj = jsonArray[i].toObject();
        if(obj["titolo"].toString() == title) {
            jsonArray.removeAt(i);
        }
    }

    QJsonDocument newDoc(jsonArray);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning("Couldn't open file for writing!");
        return;
    }
    file.write(newDoc.toJson());
    file.close();
}

void JsonLoader::insertObject(const Articolo* article) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("Couldn't open file for reading!");
        return;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    QJsonArray jsonArray = doc.array();

    QJsonObject obj;

    if(dynamic_cast<const Libro*>(article)) {
        const Libro* articolo = static_cast<const Libro*>(article);
        obj.insert("classe", "Libro");
        obj.insert("titolo", QString::fromStdString(articolo->getTitolo()));
        obj.insert("anno", article->getAnno());
        obj.insert("autore", QString::fromStdString(articolo->getAutore()));
        obj.insert("prezzo", articolo->getPrezzo());
        obj.insert("immagine", QString::fromStdString(articolo->getImmagine()));
        obj.insert("editore", QString::fromStdString(articolo->getEditore()));
        obj.insert("volumi", articolo->getVolumi());
        obj.insert("digitale", articolo->getDigitale());
    }
    else if(dynamic_cast<const Rivista*>(article)) {
        const Rivista* articolo = static_cast<const Rivista*>(article);
        obj.insert("classe", "Rivista");
        obj.insert("titolo", QString::fromStdString(articolo->getTitolo()));
        obj.insert("anno", article->getAnno());
        obj.insert("autore", QString::fromStdString(articolo->getAutore()));
        obj.insert("prezzo", articolo->getPrezzo());
        obj.insert("immagine", QString::fromStdString(articolo->getImmagine()));
        obj.insert("categoria", QString::fromStdString(articolo->getCategoria()));
        obj.insert("numero", articolo->getNumero());
        obj.insert("cadenza", QString::fromStdString(articolo->getCadenza()));
    }
    else if(dynamic_cast<const Cd*>(article)) {
        const Cd* articolo = static_cast<const Cd*>(article);
        obj.insert("classe", "Cd");
        obj.insert("titolo", QString::fromStdString(articolo->getTitolo()));
        obj.insert("anno", article->getAnno());
        obj.insert("autore", QString::fromStdString(articolo->getAutore()));
        obj.insert("prezzo", articolo->getPrezzo());
        obj.insert("immagine", QString::fromStdString(articolo->getImmagine()));
        obj.insert("durata", articolo->getDurata());
        obj.insert("ntracce", articolo->getTracce());
        obj.insert("casa_discografica", QString::fromStdString(articolo->getCasa()));
    }
    else if(dynamic_cast<const Dvd*>(article)) {
        const Dvd* articolo = static_cast<const Dvd*>(article);
        obj.insert("classe", "Dvd");
        obj.insert("titolo", QString::fromStdString(articolo->getTitolo()));
        obj.insert("anno", article->getAnno());
        obj.insert("autore", QString::fromStdString(articolo->getAutore()));
        obj.insert("prezzo", articolo->getPrezzo());
        obj.insert("immagine", QString::fromStdString(articolo->getImmagine()));
        obj.insert("regista", QString::fromStdString(articolo->getRegista()));
        obj.insert("protagonista", QString::fromStdString(articolo->getProtagonista()));
        obj.insert("genere", QString::fromStdString(articolo->getGenere()));
    }

    jsonArray.append(obj);

    QJsonDocument newDoc(jsonArray);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning("Couldn't open file for writing!");
        return;
    }
    file.write(newDoc.toJson());
    file.close();
}


void JsonLoader::editObject(const Articolo* article, const QString& oldName) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning("Couldn't open file for reading!");
        return;
    }
    QByteArray jsonData = file.readAll();
    file.close();
    QJsonDocument doc = QJsonDocument::fromJson(jsonData);
    QJsonArray jsonArray = doc.array();

    for(int i = 0; i < jsonArray.size(); ++i) {
        QJsonObject obj = jsonArray[i].toObject();
        if(obj["titolo"] == oldName) {
            obj["titolo"] = QString::fromStdString(article->getTitolo());
            obj["anno"] = article->getAnno();
            obj["autore"] = QString::fromStdString(article->getAutore());
            obj["prezzo"] = article->getPrezzo();
            obj["immagine"] = QString::fromStdString(article->getImmagine());
            if(obj["classe"] == "Libro") {
                const Libro* libroPtr = static_cast<const Libro*>(article);
                obj["editore"] = QString::fromStdString(libroPtr->getEditore());
                obj["volumi"] = libroPtr->getVolumi();
                obj["digitale"] = libroPtr->getDigitale();
            }
            else if(obj["classe"] == "Rivista") {
                const Rivista* rivistaPtr = static_cast<const Rivista*>(article);
                obj["categoria"] = QString::fromStdString(rivistaPtr->getCategoria());
                obj["numero"] = rivistaPtr->getNumero();
                obj["cadenza"] = QString::fromStdString(rivistaPtr->getCadenza());
            }
            else if(obj["classe"] == "Cd") {
                const Cd* cdPtr = static_cast<const Cd*>(article);
                obj["durata"] = cdPtr->getDurata();
                obj["ntracce"] = cdPtr->getTracce();
                obj["casa_discografica"] = QString::fromStdString(cdPtr->getCasa());
            }
            else if(obj["classe"] == "Dvd") {
                const Dvd* dvdPtr = static_cast<const Dvd*>(article);
                obj["regista"] = QString::fromStdString(dvdPtr->getRegista());
                obj["protagonista"] = QString::fromStdString(dvdPtr->getProtagonista());
                obj["genere"] = QString::fromStdString(dvdPtr->getGenere());
            }
            jsonArray[i] = obj;
        }
    }


    QJsonDocument editDoc(jsonArray);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning("Couldn't open file for writing!");
        return;
    }
    file.write(editDoc.toJson());

    file.close();
}

Articolo* JsonLoader::loadLibro(const QJsonObject& obj) {
    QString classe = obj["classe"].toString();
    QString titolo = obj["titolo"].toString();
    int anno = obj["anno"].toInt();
    QString autore = obj["autore"].toString();
    double prezzo = obj["prezzo"].toDouble();
    QString immagine = obj["immagine"].toString();

    QString editore = obj["editore"].toString();
    int volumi = obj["volumi"].toInt();
    bool digitale = obj["digitale"].toBool();

    Articolo* libro = new Libro(classe.toStdString(), titolo.toStdString(), anno, autore.toStdString(), prezzo, immagine.toStdString(),
                     editore.toStdString(), volumi, digitale);


    return libro;
}

Articolo* JsonLoader::loadRivista(const QJsonObject& obj) {
    QString classe = obj["classe"].toString();
    QString titolo = obj["titolo"].toString();
    int anno = obj["anno"].toInt();
    QString autore = obj["autore"].toString();
    double prezzo = obj["prezzo"].toDouble();
    QString immagine = obj["immagine"].toString();

    QString categoria = obj["categoria"].toString();
    int numero = obj["numero"].toInt();
    QString cadenza = obj["cadenza"].toString();

    return new Rivista(classe.toStdString(), titolo.toStdString(), anno, autore.toStdString(), prezzo, immagine.toStdString(),
                     categoria.toStdString(), numero, cadenza.toStdString());
}

Articolo* JsonLoader::loadCd(const QJsonObject& obj) {
    QString classe = obj["classe"].toString();
    QString titolo = obj["titolo"].toString();
    int anno = obj["anno"].toInt();
    QString autore = obj["autore"].toString();
    double prezzo = obj["prezzo"].toDouble();
    QString immagine = obj["immagine"].toString();

    int durata = obj["durata"].toInt();
    int tracce = obj["ntracce"].toInt();
    QString casa = obj["casa_discografica"].toString();

    return new Cd(classe.toStdString(), titolo.toStdString(), anno, autore.toStdString(), prezzo, immagine.toStdString(),
                     durata , tracce, casa.toStdString());
}

Articolo* JsonLoader::loadDvd(const QJsonObject& obj) {
    QString classe = obj["classe"].toString();
    QString titolo = obj["titolo"].toString();
    int anno = obj["anno"].toInt();
    QString autore = obj["autore"].toString();
    double prezzo = obj["prezzo"].toDouble();
    QString immagine = obj["immagine"].toString();

    QString regista = obj["regista"].toString();
    QString protagonista = obj["protagonista"].toString();
    QString genere = obj["genere"].toString();

    return new Dvd(classe.toStdString(), titolo.toStdString(), anno, autore.toStdString(), prezzo, immagine.toStdString(),
                     regista.toStdString(), protagonista.toStdString(), genere.toStdString());
}
