#include "Modifica.h"
#include "interfaccia_grafica/Biblioteca.h"
#include "../modello_logico/libro.h"
#include "../modello_logico/rivista.h"
#include "../modello_logico/cd.h"
#include "../modello_logico/dvd.h"
#include <QMessageBox>
#include <QTextEdit>
#include <QFileDialog>

Modifica::Modifica(QStackedWidget *windowsStack, const Articolo* oldArticle, const QString& oldTitle, QWidget *parent):
    QMainWindow(parent), stack(windowsStack), oldArticolo(oldArticle), oldTitolo(oldTitle) {
    saved = false;
    interfaccia = new QWidget(this);
    setCentralWidget(interfaccia);
    QVBoxLayout *layoutInterfaccia = new QVBoxLayout();
    interfaccia->setLayout(layoutInterfaccia);

    this->setStyleSheet("QWidget { background: #323232; }");

    toolbar = new QWidget(interfaccia);
    QHBoxLayout *layoutToolbar = new QHBoxLayout();
    toolbar->setLayout(layoutToolbar);
    toolbar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Maximum);

    QLabel *descrizione = new QLabel("Modifica " + oldTitolo + ":", toolbar);
    descrizione->setStyleSheet("QLabel { font: 25px; }");

    layoutToolbar->addWidget(descrizione);

    azioni = new QWidget(interfaccia);
    QVBoxLayout *layoutAzioni = new QVBoxLayout();
    azioni->setLayout(layoutAzioni);

    annulla = new QPushButton("Annulla", azioni);
    annulla->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);

    salva = new QPushButton("Salva", azioni);
    salva->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);


    layoutAzioni->addWidget(salva);
    layoutAzioni->addWidget(annulla);

    form = new QWidget(interfaccia);


    QHBoxLayout *layoutOrizzontale = new QHBoxLayout();

    layoutOrizzontale->addWidget(azioni);
    layoutOrizzontale->addWidget(form);

    formLayout = new QVBoxLayout();
    form->setLayout(formLayout);

    QPushButton *percorsoButton = new QPushButton("Apri percorso");
    percorsoButton->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    percorsoButton->setFixedSize(400,30);

    QLabel *labelTitolo = new QLabel("Titolo:", this);
    titolo = new QLineEdit( QString::fromStdString(oldArticle->getTitolo()) ,form);
    QLabel *labelAutore = new QLabel("Autore:", this);
    autore = new QLineEdit(QString::fromStdString(oldArticle->getAutore()), form);
    QLabel *labelAnno = new QLabel("Anno:", this);
    anno = new QLineEdit(QString::number(oldArticle->getAnno()), form);
    QLabel *labelPrezzo = new QLabel("Prezzo:", this);
    prezzo = new QLineEdit(QString::number(oldArticle->getPrezzo()), form);
    percorso = new QLabel(QString::fromStdString(oldArticle->getImmagine()), form);

    formLayout->addWidget(labelTitolo);
    formLayout->addWidget(titolo);
    formLayout->addWidget(labelAutore);
    formLayout->addWidget(autore);
    formLayout->addWidget(labelAnno);
    formLayout->addWidget(anno);
    formLayout->addWidget(labelPrezzo);
    formLayout->addWidget(prezzo);
    formLayout->addWidget(percorso);
    formLayout->addWidget(percorsoButton);



    layoutInterfaccia->addWidget(toolbar);
    layoutInterfaccia->addLayout(layoutOrizzontale);

    connect(annulla, &QPushButton::clicked, this, &Modifica::goBack);
    connect(salva, &QPushButton::clicked, this, &Modifica::saveEditObject);
    connect(percorsoButton, &QPushButton::clicked, this, &Modifica::selectImage);

    QList<QString> generiFilm = {
        "Azione",
        "Avventura",
        "Commedia",
        "Drammatico",
        "Fantascienza",
        "Fantasy",
        "Horror",
        "Mistero",
        "Romantico",
        "Thriller",
        "Western",
        "Animazione",
        "Documentario"
    };

    QList<QString> categorieRiviste = {
        "Attualità",
        "Economia e Finanza",
        "Moda e Lifestyle",
        "Scienza e Tecnologia",
        "Sport",
        "Cultura e Arte",
        "Salute e Benessere",
        "Viaggi e Turismo",
        "Gastronomia",
        "Intrattenimento",
        "Auto e Motori",
        "Casa e Design"
    };

    QList<QString> frequenzaRiviste = {
        "Quotidiano",
        "Settimanale",
        "Bisettimanale",
        "Mensile",
        "Bimestrale",
        "Trimestrale",
        "Semestrale",
        "Annuale"
    };

    if(dynamic_cast<const Libro*>(oldArticle)) {
        const Libro* oldLibro = static_cast<const Libro*>(oldArticle);
        QLabel *labelEditore = new QLabel("Editore:", this);
        editore = new QLineEdit(QString::fromStdString(oldLibro->getEditore()), form);
        QLabel *labelVolumi = new QLabel("Numero volumi:", this);
        volumi = new QLineEdit(QString::number(oldLibro->getVolumi()), form);
        QLabel *labelDigitale = new QLabel("Disponibile versione digitale?", this);
        digitale = new QComboBox(form);
        digitale->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        digitale->setFixedSize(400,30);
        digitale->addItem("Sì");
        digitale->addItem("No");
        if(oldLibro->getDigitale())
            digitale->setCurrentIndex(0);
        else
            digitale->setCurrentIndex(1);

        formLayout->addWidget(labelEditore);
        formLayout->addWidget(editore);
        formLayout->addWidget(labelVolumi);
        formLayout->addWidget(volumi);
        formLayout->addWidget(labelDigitale);
        formLayout->addWidget(digitale);

    }

    else if(dynamic_cast<const Rivista*>(oldArticle)) {
        const Rivista* oldRivista = static_cast<const Rivista*>(oldArticle);
        QLabel *labelCategoria = new QLabel("Categoria:", this);
        categoria = new QComboBox(form);
        categoria->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        categoria->setFixedSize(400,30);
        categoria->addItems(categorieRiviste);
        for (int i = 0; i < categoria->count(); ++i) {
            if (categoria->itemText(i) == QString::fromStdString(oldRivista->getCategoria())) {
                categoria->setCurrentIndex(i);
                break;
            }
        }

        QLabel *labelNumero = new QLabel("Numero:", this);
        numero = new QLineEdit(QString::number(oldRivista->getNumero()), form);

        QLabel *labelFrequenza = new QLabel("Cadenza:", this);
        frequenza = new QComboBox(form);
        frequenza->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        frequenza->setFixedSize(400,30);
        frequenza->addItems(frequenzaRiviste);
        for (int i = 0; i < frequenza->count(); ++i) {
            if (frequenza->itemText(i) == QString::fromStdString(oldRivista->getCadenza())) {
                frequenza->setCurrentIndex(i);
                break;
            }
        }

        formLayout->addWidget(labelCategoria);
        formLayout->addWidget(categoria);
        formLayout->addWidget(labelNumero);
        formLayout->addWidget(numero);
        formLayout->addWidget(labelFrequenza);
        formLayout->addWidget(frequenza);
    }

    else if(dynamic_cast<const Cd*>(oldArticle)) {
        const Cd* oldCd = static_cast<const Cd*>(oldArticle);
        QLabel *labelDurata = new QLabel("Durata totale:", this);
        durata = new QLineEdit(QString::number(oldCd->getDurata()), form);
        QLabel *labelTracce = new QLabel("Numero tracce del disco:", this);
        tracce = new QLineEdit(QString::number(oldCd->getTracce()), form);
        QLabel *labelCasa = new QLabel("Casa discografica:", this);
        casa = new QLineEdit(QString::fromStdString(oldCd->getCasa()), form);

        formLayout->addWidget(labelDurata);
        formLayout->addWidget(durata);
        formLayout->addWidget(labelTracce);
        formLayout->addWidget(tracce);
        formLayout->addWidget(labelCasa);
        formLayout->addWidget(casa);
    }

    else if(dynamic_cast<const Dvd*>(oldArticle)) {
        const Dvd* oldDvd = static_cast<const Dvd*>(oldArticle);
        QLabel *labelRegista = new QLabel("Regista:", this);
        regista = new QLineEdit(QString::fromStdString(oldDvd->getRegista()), form);
        QLabel *labelProtagonista = new QLabel("Attore protagonista:", this);
        protagonista = new QLineEdit(QString::fromStdString(oldDvd->getProtagonista()), form);
        QLabel *labelGenere = new QLabel("Genere:", this);
        genere = new QComboBox(form);
        genere->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        genere->setFixedSize(400,30);
        genere->addItems(generiFilm);
        for (int i = 0; i < genere->count(); ++i) {
            if (genere->itemText(i) == QString::fromStdString(oldDvd->getGenere())) {
                genere->setCurrentIndex(i);
                break;
            }
        }

        formLayout->addWidget(labelRegista);
        formLayout->addWidget(regista);
        formLayout->addWidget(labelProtagonista);
        formLayout->addWidget(protagonista);
        formLayout->addWidget(labelGenere);
        formLayout->addWidget(genere);
    }
    else
        delete this;


}

Modifica::~Modifica(){}

bool Modifica::getSaved() const {
    return saved;
}

void Modifica::selectImage() {
    path = QFileDialog::getOpenFileName(this, tr("Scegli immagine"), "IMG/");
    QFileInfo fi(path);
    path = fi.fileName();
    percorso->setText(":/IMG/" + path);
}

void Modifica::goBack() {
    stack->setCurrentIndex(1);
    stack->setWindowTitle("Catalogo");
    delete this;
}

bool Modifica::checkFields() {
    if(dynamic_cast<const Libro*>(oldArticolo)) {
        if((prezzo->text()).toDouble() && (anno->text().toInt()) && (volumi->text().toInt()))
            return true;
        else
            return false;
    }
    else if(dynamic_cast<const Rivista*>(oldArticolo)) {
        if((prezzo->text()).toDouble() && (anno->text().toInt()) && (numero->text().toInt()))
            return true;
        else
            return false;
    }
    else if(dynamic_cast<const Cd*>(oldArticolo)) {
        if((prezzo->text()).toDouble() && (anno->text().toInt()) && (durata->text().toInt()) && (tracce->text().toInt()))
            return true;
        else
            return false;
    }
    else if(dynamic_cast<const Dvd*>(oldArticolo)) {
        if((prezzo->text()).toDouble() && (anno->text().toInt()))
            return true;
        else
            return false;
    }
    else
        return false;
    //return true;
}

void Modifica::saveEditObject() {

    saved = this->checkFields();
    if(saved) {
        stack->setCurrentIndex(1);
        stack->setWindowTitle("Catalogo");
        emit objectSaved();
    }
    else {
        QMessageBox::information(this, "Modifica articolo", "Uno o più formati invalidi");
        return;
    }
}

Articolo* Modifica::returnArticle() {
    if(saved == false)
        return nullptr;
    else {
        if(dynamic_cast<const Libro*>(oldArticolo)) {
            return new Libro("libro", (titolo->text()).toStdString(), (anno->text()).toInt(),
                             (autore->text()).toStdString(), (prezzo->text()).toDouble(), percorso->text().toStdString(),
                             (editore->text()).toStdString(), (volumi->text()).toInt(), (digitale->currentText()).toInt());

        }

        else if(dynamic_cast<const Rivista*>(oldArticolo)) {
            return new Rivista("rivista", (titolo->text()).toStdString(), (anno->text()).toInt(),
                               (autore->text()).toStdString(), (prezzo->text()).toDouble(), percorso->text().toStdString(),
                               (categoria->currentText()).toStdString(), (numero->text()).toInt(), (frequenza->currentText()).toStdString());
        }

        else if(dynamic_cast<const Cd*>(oldArticolo)) {
            return new Cd("cd", (titolo->text()).toStdString(), (anno->text()).toInt(),
                          (autore->text()).toStdString(), (prezzo->text()).toDouble(), percorso->text().toStdString(),
                          (durata->text()).toInt(), (tracce->text()).toInt(), (casa->text()).toStdString());
        }

        else if(dynamic_cast<const Dvd*>(oldArticolo)) {
            return new Dvd("dvd", (titolo->text()).toStdString(), (anno->text()).toInt(),
                           (autore->text()).toStdString(), (prezzo->text()).toDouble(), percorso->text().toStdString(),
                           (regista->text()).toStdString(), (protagonista->text()).toStdString(), (genere->currentText()).toStdString());
        }
        else
            return nullptr;
    }

}


QString Modifica::getOldName() const {
    return oldTitolo;
}
