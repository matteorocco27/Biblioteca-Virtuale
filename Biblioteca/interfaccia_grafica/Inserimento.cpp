#include "interfaccia_grafica/Inserimento.h"
#include "interfaccia_grafica/Biblioteca.h"
#include "../modello_logico/libro.h"
#include "../modello_logico/rivista.h"
#include "../modello_logico/cd.h"
#include "../modello_logico/dvd.h"
#include <QMessageBox>
#include <QTextEdit>
#include <QFileDialog>

Inserimento::Inserimento(QStackedWidget *windowsStack, const QString& className, QWidget *parent):
        QMainWindow(parent), stack(windowsStack), nomeClasse(className) {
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

    QLabel *descrizione = new QLabel("Inserisci nuovo articolo", toolbar);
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
    titolo = new QLineEdit(form);
    QLabel *labelAutore = new QLabel("Autore:", this);
    autore = new QLineEdit(form);
    QLabel *labelAnno = new QLabel("Anno:", this);
    anno = new QLineEdit(form);
    QLabel *labelPrezzo = new QLabel("Prezzo:", this);
    prezzo = new QLineEdit(form);
    percorso = new QLabel("Seleziona il percorso", form);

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

    connect(annulla, &QPushButton::clicked, this, &Inserimento::goBack);
    connect(salva, &QPushButton::clicked, this, &Inserimento::saveNewObject);
    connect(percorsoButton, &QPushButton::clicked, this, &Inserimento::selectImage);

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
        "Casa e Design",
        "Musica"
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

    if(nomeClasse == "Libro") {
        QLabel *labelEditore = new QLabel("Editore:", this);
        editore = new QLineEdit(form);
        QLabel *labelVolumi = new QLabel("Numero volumi:", this);
        volumi = new QLineEdit(form);
        QLabel *labelDigitale = new QLabel("Disponibile versione digitale?", this);
        digitale = new QComboBox(form);
        digitale->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        digitale->setFixedSize(400,30);
        digitale->addItem("Sì");
        digitale->addItem("No");

        formLayout->addWidget(labelEditore);
        formLayout->addWidget(editore);
        formLayout->addWidget(labelVolumi);
        formLayout->addWidget(volumi);
        formLayout->addWidget(labelDigitale);
        formLayout->addWidget(digitale);

    }

    else if(nomeClasse == "Rivista") {
        QLabel *labelCategoria = new QLabel("Categoria:", this);
        categoria = new QComboBox(form);
        categoria->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        categoria->setFixedSize(400,30);
        categoria->addItems(categorieRiviste);
        QLabel *labelNumero = new QLabel("Numero:", this);
        numero = new QLineEdit(form);
        QLabel *labelFrequenza = new QLabel("Cadenza:", this);
        frequenza = new QComboBox(form);
        frequenza->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        frequenza->setFixedSize(400,30);
        frequenza->addItems(frequenzaRiviste);

        formLayout->addWidget(labelCategoria);
        formLayout->addWidget(categoria);
        formLayout->addWidget(labelNumero);
        formLayout->addWidget(numero);
        formLayout->addWidget(labelFrequenza);
        formLayout->addWidget(frequenza);
    }

    else if(nomeClasse == "Cd") {
        QLabel *labelDurata = new QLabel("Durata totale:", this);
        durata = new QLineEdit(form);
        QLabel *labelTracce = new QLabel("Numero tracce del disco:", this);
        tracce = new QLineEdit(form);
        QLabel *labelCasa = new QLabel("Casa discografica:", this);
        casa = new QLineEdit(form);

        formLayout->addWidget(labelDurata);
        formLayout->addWidget(durata);
        formLayout->addWidget(labelTracce);
        formLayout->addWidget(tracce);
        formLayout->addWidget(labelCasa);
        formLayout->addWidget(casa);
    }

    else if(nomeClasse == "Dvd") {
        QLabel *labelRegista = new QLabel("Regista:", this);
        regista = new QLineEdit(form);
        QLabel *labelProtagonista = new QLabel("Attore protagonista:", this);
        protagonista = new QLineEdit(form);
        QLabel *labelGenere = new QLabel("Genere:", this);
        genere = new QComboBox(form);
        genere->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
        genere->setFixedSize(400,30);
        genere->addItems(generiFilm);

        formLayout->addWidget(labelRegista);
        formLayout->addWidget(regista);
        formLayout->addWidget(labelProtagonista);
        formLayout->addWidget(protagonista);
        formLayout->addWidget(labelGenere);
        formLayout->addWidget(genere);
    }


}

Inserimento::~Inserimento(){}

bool Inserimento::getSaved() const {
    return saved;
}

void Inserimento::selectImage() {
    path = QFileDialog::getOpenFileName(this, tr("Choose image"), "IMG/");
    QFileInfo fi(path);
    path = fi.fileName();
    percorso->setText(path);
}

void Inserimento::goBack() {
    stack->setCurrentIndex(1);
    stack->setWindowTitle("Catalogo");
    delete this;
}

bool Inserimento::checkFields() {
    if(this->nomeClasse == "Libro") {
        if((prezzo->text()).toDouble() && (anno->text().toInt()) && (volumi->text().toInt()))
            return true;
        else
            return false;
    }
    else if(this->nomeClasse == "Rivista") {
        if((prezzo->text()).toDouble() && (anno->text().toInt()) && (numero->text().toInt()))
            return true;
        else
            return false;
    }
    else if(this->nomeClasse == "Cd") {
        if((prezzo->text()).toDouble() && (anno->text().toInt()) && (durata->text().toInt()) && (tracce->text().toInt()))
            return true;
        else
            return false;
    }
    else if(this->nomeClasse == "Dvd") {
        if((prezzo->text()).toDouble() && (anno->text().toInt()))
            return true;
        else
            return false;
    }
    else
        return false;
    //return true;
}

void Inserimento::saveNewObject() {
    saved = this->checkFields();
    if(saved) {
        stack->setCurrentIndex(1);
        stack->setWindowTitle("Catalogo");
        emit objectSaved();

    }
    else {
        QMessageBox::critical(this, "Inserisci articolo", "Uno o più formati invalidi");
    }
}

Articolo* Inserimento::returnArticle() {
    if(saved == false)
        return nullptr;
    else {
        if(this->nomeClasse == "Libro") {
            return new Libro("Libro", (titolo->text()).toStdString(), (anno->text()).toInt(),
                             (autore->text()).toStdString(), (prezzo->text()).toDouble(), ":/IMG/" + path.toStdString(),
                             (editore->text()).toStdString(), (volumi->text()).toInt(), (digitale->currentText()).toInt());

        }

        else if(this->nomeClasse == "Rivista") {
            return new Rivista("Rivista", (titolo->text()).toStdString(), (anno->text()).toInt(),
                             (autore->text()).toStdString(), (prezzo->text()).toDouble(), ":/IMG/" + path.toStdString(),
                             (categoria->currentText()).toStdString(), (numero->text()).toInt(), (frequenza->currentText()).toStdString());
        }

        else if(this->nomeClasse == "Cd") {
            return new Cd("Cd", (titolo->text()).toStdString(), (anno->text()).toInt(),
                               (autore->text()).toStdString(), (prezzo->text()).toDouble(), ":/IMG/" + path.toStdString(),
                               (durata->text()).toInt(), (tracce->text()).toInt(), (casa->text()).toStdString());
        }

        else if(this->nomeClasse == "Dvd") {
            return new Dvd("Dvd", (titolo->text()).toStdString(), (anno->text()).toInt(),
                          (autore->text()).toStdString(), (prezzo->text()).toDouble(), ":/IMG/" + path.toStdString(),
                          (regista->text()).toStdString(), (protagonista->text()).toStdString(), (genere->currentText()).toStdString());
        }
        else
            return nullptr;
    }

}
