#include "libro.h"

Libro::Libro(string classe, string title, int year, string author, double price, string image, string publisher, int volumes, bool digital)
    : Articolo(classe, title, year, author, price, image), editore(publisher), volumi(volumes), digitale(digital) {

}

string Libro::getEditore() const {
    return editore;
}

int Libro::getVolumi() const {
    return volumi;
}

bool Libro::getDigitale() const {
    return digitale;
}

void Libro::setEditore(const string& newPublisher) {
    editore = newPublisher;
}
    
void Libro::setVolumi(const int& newVolumes) {
    volumi = newVolumes;
}

void Libro::setDigitale(const bool &newDigital) {
    digitale = newDigital;
}

void Libro::accept(Visitor *visitor) {
    visitor->visit(this);
}
