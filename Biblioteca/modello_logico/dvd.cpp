#include "dvd.h"

Dvd::Dvd(string classe, string title, int year, string author, double price, string image, string director, string starring, string genre)
    : Articolo(classe, title, year, author, price, image), regista(director), protagonista(starring), genere(genre) {

}

string Dvd::getRegista() const {
    return regista;
}

string Dvd::getProtagonista() const {
    return protagonista;
}

string Dvd::getGenere() const {
    return genere;
}

void Dvd::setRegista(const string& newDirector) {
    regista = newDirector;
}

void Dvd::setProtagonista(const string& newStarring) {
    protagonista = newStarring;
}

void Dvd::setGenere(const string& newGenre) {
    genere = newGenre;
}

void Dvd::accept(Visitor *visitor) {
    visitor->visit(this);
}
