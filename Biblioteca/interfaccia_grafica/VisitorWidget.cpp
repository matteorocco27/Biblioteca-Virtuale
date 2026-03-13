#include "VisitorWidget.h"
#include <QGridLayout>
#include <QLabel>
#include <QDebug>

#include "../modello_logico/articolo.h"
#include "../modello_logico/libro.h"
#include "../modello_logico/rivista.h"
#include "../modello_logico/cd.h"
#include "../modello_logico/dvd.h"

VisitorWidget::VisitorWidget(): widget(new QWidget), layout(new QGridLayout) {
    widget->setLayout(layout);
}

QWidget* VisitorWidget::getWidget() const {
    return widget;
}

void VisitorWidget::visit(Articolo *articolo) {
    layout->expandingDirections();
    QLabel *image = new QLabel(widget);
    QString path = QString::fromStdString(articolo->getImmagine());

    QPixmap pixmap(path);

    pixmap = pixmap.scaled(250, 350);

    image->setPixmap(pixmap);
    image->setAlignment(Qt::AlignCenter);



    QLabel *titolo = new QLabel(widget);
    titolo->setText(QString::fromStdString(articolo->getTitolo()));
    titolo->setStyleSheet(
        "font-size: 34px;"      // Imposta la dimensione del testo
        "font-weight: bold;"    // Rende il testo in grassetto
        "font-family: Comic Sans MS;"   // Specifica il font
        );
    layout->addWidget(titolo, 0, 0, 1, 4, Qt::AlignCenter);

    layout->addWidget(image, 1, 0, 6, 2);

    QLabel *autore = new QLabel(widget);
    autore->setText(QString("<div style='text-align: center;'><b>Autore</b></div>") + QString::fromStdString(articolo->getAutore()));

    layout->addWidget(autore, 1, 2, 1, 2, Qt::AlignCenter);

    QLabel *anno = new QLabel(widget);
    anno->setText(QString("<div style='text-align: center;'><b>Anno</b></div>") + QString::number(articolo->getAnno()));
    layout->addWidget(anno, 2, 2, 1, 2, Qt::AlignCenter);

    QLabel *prezzo = new QLabel(widget);
    prezzo->setText(QString("<div style='text-align: center;'><b>Prezzo</b></div>") + "€" + QString::number(articolo->getPrezzo()));
    layout->addWidget(prezzo, 3, 2, 1, 2, Qt::AlignCenter);


}

void VisitorWidget::visit(Libro *libro) {
    visit(static_cast<Articolo*>(libro));

    QLabel *editore = new QLabel(widget);
    editore->setText(QString("<div style='text-align: center;'><b>Editore</b></div>") + QString::fromStdString(libro->getEditore()));
    layout->addWidget(editore, 4, 2, 1, 2, Qt::AlignCenter);

    QLabel *nvolumi = new QLabel(widget);
    nvolumi->setText(QString("<div style='text-align: center;'><b>Volumi</b></div>") + QString::number(libro->getVolumi()));
    layout->addWidget(nvolumi, 5, 2, 1, 2, Qt::AlignCenter);

    QLabel *digitale = new QLabel(widget);
    digitale->setText(libro->getDigitale() ? QString("<div style='text-align: center;'><b>Formato disponibile</b></div>") + "Digitale disponibile" :
                          QString("<div style='text-align: center;'><b>Formato disponibile</b></div>") + "Solo cartaceo");
    layout->addWidget(digitale, 6, 2, 1, 2, Qt::AlignCenter);


}

void VisitorWidget::visit(Rivista *rivista) {
    visit(static_cast<Articolo*>(rivista));

    QLabel *categoria = new QLabel(widget);
    categoria->setText(QString("<div style='text-align: center;'><b>Categoria</b></div>") + QString::fromStdString(rivista->getCategoria()));
    layout->addWidget(categoria, 4, 2, 1, 2, Qt::AlignCenter);

    QLabel *numero = new QLabel(widget);
    numero->setText(QString("<div style='text-align: center;'><b>Numero</b></div>") + QString::number(rivista->getNumero()));
    layout->addWidget(numero, 5, 2, 1, 2, Qt::AlignCenter);

    QLabel *cadenza = new QLabel(widget);
    cadenza->setText(QString("<div style='text-align: center;'><b>Cadenza</b></div>") + QString::fromStdString(rivista->getCadenza()));
    layout->addWidget(cadenza, 6, 2, 1, 2, Qt::AlignCenter);

}

void VisitorWidget::visit(Cd *cd) {
    visit(static_cast<Articolo*>(cd));

    QLabel *durata = new QLabel(widget);
    durata->setText(QString("<div style='text-align: center;'><b>Durata totale (min)</b></div>") + QString::number(cd->getDurata()));
    layout->addWidget(durata, 4, 2, 1, 2, Qt::AlignCenter);

    QLabel *ntracce = new QLabel(widget);
    ntracce->setText(QString("<div style='text-align: center;'><b>Numero tracce</b></div>") + QString::number(cd->getTracce()));
    layout->addWidget(ntracce, 5, 2, 1, 2, Qt::AlignCenter);

    QLabel *casa = new QLabel(widget);
    casa->setText(QString("<div style='text-align: center;'><b>Casa discografica</b></div>") + QString::fromStdString(cd->getCasa()));
    layout->addWidget(casa, 6, 2, 1, 2, Qt::AlignCenter);

}

void VisitorWidget::visit(Dvd *dvd) {
    visit(static_cast<Articolo*>(dvd));

    QLabel *regista = new QLabel(widget);
    regista->setText(QString("<div style='text-align: center;'><b>Regista</b></div>") + QString::fromStdString(dvd->getRegista()));
    layout->addWidget(regista, 4, 2, 1, 2, Qt::AlignCenter);

    QLabel *protagonista = new QLabel(widget);
    protagonista->setText(QString("<div style='text-align: center;'><b>Protagonista</b></div>") + QString::fromStdString(dvd->getProtagonista()));
    layout->addWidget(protagonista, 5, 2, 1, 2, Qt::AlignCenter);

    QLabel *genere = new QLabel(widget);
    genere->setText(QString("<div style='text-align: center;'><b>Genere</b></div>") + QString::fromStdString(dvd->getGenere()));
    layout->addWidget(genere, 6, 2, 1, 2, Qt::AlignCenter);

}
