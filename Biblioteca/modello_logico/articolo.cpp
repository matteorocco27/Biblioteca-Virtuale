#include "articolo.h"

Articolo::Articolo(string classe, string title, int year, string author, double price, string image)
    : classe(classe), titolo(title), anno(year), autore(author), prezzo(price), immagine(image) {

}

string Articolo::getClasse() const {
    return classe;
}

string Articolo::getTitolo() const {
    return titolo;
}

int Articolo::getAnno() const {
    return anno;
}

string Articolo::getAutore() const {
    return autore;
}

double Articolo::getPrezzo() const {
    return prezzo;
}

string Articolo::getImmagine() const {
    return immagine;
}

void Articolo::setClasse(const string &newClasse) {
    classe = newClasse;
}

void Articolo::setTitolo(const string &newTitle) {
    titolo = newTitle;
}

void Articolo::setAnno(const int &newYear) {
    anno = newYear;
}

void Articolo::setAutore(const string &newAuthor) {
    autore = newAuthor;
}

void Articolo::setPrezzo(const double &newPrice) {
    prezzo = newPrice;
}

void Articolo::setImmagine(const string &newImage) {
    immagine = newImage;
}
