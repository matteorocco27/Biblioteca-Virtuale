#include "Biblioteca.h"
#include "MainWindow.h"
#include "Inserimento.h"
#include <QToolBar>
#include <QScrollArea>
#include <QEvent>
#include <QTimer>
#include <QMessageBox>
#include <QFileDialog>

Biblioteca::Biblioteca(QStackedWidget *windowsStack, QWidget *parent): QMainWindow(parent), stack(windowsStack) {

    this->setStyleSheet("QWidget { background: #323232; }");

    interfaccia = new QWidget(this);
    setCentralWidget(interfaccia);
    QVBoxLayout *layoutInterfaccia = new QVBoxLayout();
    interfaccia->setLayout(layoutInterfaccia);

    toolbar = new QWidget(interfaccia);
    QHBoxLayout *layoutToolbar = new QHBoxLayout();
    toolbar->setLayout(layoutToolbar);


    indietro = new QPushButton("Esci", toolbar);

    ordinaper = new QComboBox(toolbar);
    ordinaper->setPlaceholderText("Ordina per");
    ordinaper->addItem("Nome (A-Z)");
    ordinaper->addItem("Nome (Z-A)");
    ordinaper->addItem("Anno (Crescente)");
    ordinaper->addItem("Anno (Decrescente)");
    ordinaper->addItem("Prezzo (Più caro)");
    ordinaper->addItem("Prezzo (Meno caro)");

    cerca = new QLineEdit(toolbar);
    cerca->setPlaceholderText("Cerca per titolo, autore o categoria");
    cerca->setStyleSheet("QLineEdit { background: #242424; }");

    layoutToolbar->addWidget(indietro);
    layoutToolbar->addWidget(ordinaper);
    layoutToolbar->addWidget(cerca);

    azioni = new QWidget(interfaccia);
    QVBoxLayout *layoutAzioni = new QVBoxLayout();
    azioni->setLayout(layoutAzioni);
    azioni->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Maximum);

    carica = new QPushButton("Carica Database", azioni);

    QLabel *nuovoLabel = new QLabel("Inserisci nuovo articolo:");
    nuovoLabel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Maximum);

    nuovo = new QComboBox(azioni);
    nuovo->addItem("Seleziona un'opzione");
    nuovo->addItem("Libro");
    nuovo->addItem("Rivista");
    nuovo->addItem("Cd");
    nuovo->addItem("Dvd");

    nuovo->setCurrentIndex(0);

    connect(nuovo, &QComboBox::currentIndexChanged, this, [this](int index) {
        if (index != 0) {
            QTimer::singleShot(1000, this, [this]() {
                nuovo->setCurrentIndex(0);
            });
        }
    });

    edit = new QPushButton("Modifica", azioni);

    elimina = new QPushButton("Elimina", azioni);

    layoutAzioni->addWidget(carica);
    layoutAzioni->addSpacing(100);
    layoutAzioni->addWidget(nuovoLabel);
    layoutAzioni->addWidget(nuovo);
    layoutAzioni->addSpacing(200);
    layoutAzioni->addWidget(edit);
    layoutAzioni->addSpacing(100);
    layoutAzioni->addWidget(elimina);

    scrollArea = new QScrollArea(interfaccia);
    scrollArea->setWidgetResizable(true);
    scrollArea->viewport()->setAttribute(Qt::WA_TransparentForMouseEvents, false);

    QHBoxLayout *layoutOrizzontale = new QHBoxLayout();

    layoutOrizzontale->addWidget(azioni);
    layoutOrizzontale->addWidget(scrollArea);


    layoutInterfaccia->addWidget(toolbar);
    layoutInterfaccia->addLayout(layoutOrizzontale);

    connect(indietro, &QPushButton::clicked, this, &Biblioteca::toHomePage);

    connect(elimina, &QPushButton::clicked, this, &Biblioteca::deleteSelectedWidget);

    connect(nuovo, &QComboBox::currentTextChanged, this, [this](const QString &text) {
        if (text != "Seleziona un'opzione") {
            newArticle();  // Senza parametri
        }
    });

    connect(edit, &QPushButton::clicked, this, &Biblioteca::editArticle);
    connect(ordinaper, &QComboBox::currentTextChanged, this, &Biblioteca::updateArea);
    connect(cerca, &QLineEdit::textChanged, this, &Biblioteca::updateArea);
    connect(carica, &QPushButton::clicked, this, &Biblioteca::chooseJson);


}

void Biblioteca::createView() {
    biblioteca = fileArticoli->createArticles();
    //qDebug() << "Numero di articoli caricati:" << biblioteca.size(); // Debug

    scrollWidget = new QWidget(interfaccia);
    layoutScroll = new QGridLayout(scrollWidget);
    layoutScroll->setContentsMargins(1, 1, 1, 1);
    layoutScroll->setSpacing(10);
    scrollWidget->setLayout(layoutScroll);
    layoutScroll->setSizeConstraint(QLayout::SetMinAndMaxSize);


    if(ordinaper->currentIndex() == 0) {
        std::sort(biblioteca.begin(), biblioteca.end(), [](Articolo* a, Articolo* b){
            return a->getTitolo() < b->getTitolo();
        });
    }
    if(ordinaper->currentIndex() == 1) {
        std::sort(biblioteca.begin(), biblioteca.end(), [](Articolo* a, Articolo* b){
            return a->getTitolo() > b->getTitolo();
        });
    }
    if(ordinaper->currentIndex() == 2) {
        std::sort(biblioteca.begin(), biblioteca.end(), [](Articolo* a, Articolo* b){
            return a->getAnno() < b->getAnno();
        });
    }
    if(ordinaper->currentIndex() == 3) {
        std::sort(biblioteca.begin(), biblioteca.end(), [](Articolo* a, Articolo* b){
            return a->getAnno() > b->getAnno();
        });
    }
    if(ordinaper->currentIndex() == 4) {
        std::sort(biblioteca.begin(), biblioteca.end(), [](Articolo* a, Articolo* b){
            return a->getPrezzo() > b->getPrezzo();
        });
    }
    if(ordinaper->currentIndex() == 5) {
        std::sort(biblioteca.begin(), biblioteca.end(), [](Articolo* a, Articolo* b){
            return a->getPrezzo() < b->getPrezzo();
        });
    }

    if(biblioteca.isEmpty()) {
        QLabel *biblioVuota = new QLabel("Il file caricato non contiene nessun elemento.", this);
        layoutScroll->addWidget(biblioVuota, 0, 0, Qt::AlignCenter);
    }
    else {
        int row = 0, col = 0;

        for(QList<Articolo*>::ConstIterator cit = biblioteca.cbegin(); cit != biblioteca.cend(); ++cit) {
            if(QString::fromStdString((*cit)->getTitolo()).contains(cerca->text(), Qt::CaseSensitivity::CaseInsensitive)
                || QString::fromStdString((*cit)->getClasse()).startsWith(cerca->text(), Qt::CaseSensitivity::CaseInsensitive)
                || QString::fromStdString((*cit)->getAutore()).contains(cerca->text(), Qt::CaseSensitivity::CaseInsensitive)) {
                Visitor* visitor = new VisitorWidget();
                (*cit)->accept(visitor);
                QWidget* widget = (static_cast<VisitorWidget*>(visitor))->getWidget();
                widget->installEventFilter(this);

                QVBoxLayout* layout = new QVBoxLayout();

                widget->setStyleSheet("background: #454545; padding: 10px;");

                layout->addWidget(widget);

                if (!widget) {
                    qDebug() << "Errore: widget restituito è NULL!";
                    continue;
                }

                widget->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
                widget->setFixedWidth(550);

                layoutScroll->addWidget(widget, row, col);
                col++;
                if(col>2) {
                    col = 0;
                    row++;
                }

                delete visitor;
            }
        }
    }
    scrollArea->setWidget(scrollWidget);
    layoutScroll->update();
    scrollWidget->update();
    scrollArea->update();
}

void Biblioteca::toHomePage() {
    stack->setCurrentIndex(0);
    stack->setWindowTitle("Benvenuto");
}


void Biblioteca::selectWidget(QWidget *widget) {
    if (selectedWidget == widget) {
        // Se è già selezionato, deselezionalo
        selectedWidget->setStyleSheet("background: #454545; padding: 10px;");
        selectedWidget = nullptr;
    } else {
        // Deseleziona il precedente widget selezionato
        if (selectedWidget) {
            selectedWidget->setStyleSheet("background: #454545; padding: 10px;");
        }
        // Seleziona il nuovo widget
        selectedWidget = widget;
        selectedWidget->setStyleSheet("background: grey; padding: 10px;"); // Bordo evidenziato per indicare selezione
    }
}

bool Biblioteca::deleteConfirm(QWidget *parent) {
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(parent, "Conferma Eliminazione",
                                  "Sei sicuro di voler eliminare questo elemento?",
                                  QMessageBox::Yes | QMessageBox::No);

    return (reply == QMessageBox::Yes);
}


void Biblioteca::deleteSelectedWidget() {
    if (selectedWidget) {
        if(deleteConfirm(this)) {
            QList<QObject*> children = selectedWidget->children();
            QObject *child = children[2];
            QLabel *title = static_cast<QLabel*>(qobject_cast<QWidget*>(child));
            QString articleName = title->text();

            fileArticoli->deleteObject(articleName);

            selectedWidget = nullptr;
            updateArea();
        }
        else
            return;
    }
    else {
        QMessageBox::information(this, "Elimina articolo", "Selezionare un articolo da eliminare");
        return;
    }
}

bool Biblioteca::eventFilter(QObject *obj, QEvent *event) {
    if (event->type() == QEvent::MouseButtonPress) {
        QWidget *clickedWidget = qobject_cast<QWidget*>(obj);
        if (clickedWidget) {
            selectWidget(clickedWidget);
        }
    }
    return QWidget::eventFilter(obj, event);
}


void Biblioteca::updateArea() {
    delete scrollWidget;
    createView();
}


void Biblioteca::newArticle() {
    inserimento = new Inserimento(stack, nuovo->currentText(), this);
    stack->addWidget(inserimento);
    stack->setCurrentIndex(2);
    stack->setWindowTitle("Inserisci articolo");
    connect(inserimento, &Inserimento::objectSaved, this, &Biblioteca::saveNewArticle);
}

void Biblioteca::editArticle() {
    if(selectedWidget) {
        QList<QObject*> children = selectedWidget->children();
        QObject *child = children[2];
        QLabel *title = static_cast<QLabel*>(qobject_cast<QWidget*>(child));
        QString articleName = title->text();
        for(auto cit = biblioteca.cbegin(); cit != biblioteca.cend(); ++cit) {
            if((*cit)->getTitolo() == articleName.toStdString())
                articolo = *cit;
        }
        selectedWidget->setStyleSheet("background: #454545; padding: 10px;");
        selectedWidget = nullptr;
        modifica = new Modifica(stack, articolo, articleName, this);
        stack->addWidget(modifica);
        stack->setCurrentIndex(2);
        stack->setWindowTitle("Modifica articolo");
        connect(modifica, &Modifica::objectSaved, this, &Biblioteca::saveEditArticle);
    }
    else {
        QMessageBox::information(this, "Modifica articolo", "Selezionare un articolo da modificare");
        return;
    }
}


void Biblioteca::saveNewArticle() {
    if(inserimento->getSaved()){
        articolo = inserimento->returnArticle();
        if(articolo) {
            for(QList<Articolo*>::ConstIterator cit = biblioteca.cbegin(); cit != biblioteca.cend(); ++cit) {
                if((*cit)->getTitolo() == articolo->getTitolo()) {
                    QMessageBox::critical(this, "Inserisci articolo", "Esiste già un articolo dal titolo "
                                            + QString::fromStdString(articolo->getTitolo()) + ", l'inserimento è annullato.");
                    delete inserimento;
                    return;
                }
            }
            fileArticoli->insertObject(articolo);
            updateArea();
            delete inserimento;
        }
    }
    else {
        delete inserimento;
    }


}

void Biblioteca::saveEditArticle() {
    if(modifica->getSaved()){
        articolo = modifica->returnArticle();
        if(articolo) {
            int count = 0;
            for(QList<Articolo*>::ConstIterator cit = biblioteca.cbegin(); cit != biblioteca.cend(); ++cit) {
                if((*cit)->getTitolo() == articolo->getTitolo())
                    count++;
            }
            if(count>1) {
                QMessageBox::critical(this, "Modifica articolo", "Esiste già un articolo dal titolo "
                                                                      + QString::fromStdString(articolo->getTitolo()) + ", la modifica è annullata.");
                delete modifica;
                return;
            }
            fileArticoli->editObject(articolo, modifica->getOldName());
            biblioteca = fileArticoli->createArticles();
            updateArea();
            delete modifica;
        }
    }
    else {
        delete modifica;
    }


}


void Biblioteca::chooseJson() {
    path = QFileDialog::getOpenFileName(this, tr("Scegli file JSON"), "", tr("JSON files (*.json)"));
    fileArticoli = new JsonLoader(path);
    createView();
}
