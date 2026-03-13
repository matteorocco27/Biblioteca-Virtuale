#include "rivista.h"

Rivista::Rivista(string classe, string title, int year, string author, double price, string image, string category, int number, string frequency)
    : Articolo(classe, title, year, author, price, image), categoria(category), numero(number), cadenza(frequency) {

}

string Rivista::getCategoria() const {
    return categoria;
}

int Rivista::getNumero() const {
    return numero;
}

string Rivista::getCadenza() const {
    return cadenza;
}

void Rivista::setCategoria(const string& newCategory) {
    categoria = newCategory;
}

void Rivista::setNumero(const int& newNumber) {
    numero = newNumber;
}

void Rivista::setCadenza(const string& newFrequency) {
    cadenza = newFrequency;
}

void Rivista::accept(Visitor *visitor) {
    visitor->visit(this);
}
