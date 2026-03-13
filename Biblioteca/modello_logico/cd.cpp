#include "cd.h"

Cd::Cd(string classe, string title, int year, string author, double price, string image, int length, int tracks, string record_company)
    : Articolo(classe, title, year, author, price, image), durata(length), tracce(tracks), casa_discografica(record_company) {

}

int Cd::getDurata() const {
    return durata;
}

int Cd::getTracce() const {
    return tracce;
}

string Cd::getCasa() const {
    return casa_discografica;
}

void Cd::setDurata(const int& newLength) {
    durata = newLength;
}

void Cd::setTracce(const int& newTracks) {
    tracce = newTracks;
}

void Cd::setCasa(const string& newRecord_company) {
    casa_discografica = newRecord_company;
}

void Cd::accept(Visitor *visitor) {
    visitor->visit(this);
}
