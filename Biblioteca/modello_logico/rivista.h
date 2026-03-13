#ifndef rivista_h
#define rivista_h

#include "articolo.h"
#include <string>
using std::string;


class Rivista: public Articolo {
public:
    Rivista(string classe, string title, int year, string author, double price, string image, string category, int number, string frequency);
    virtual ~Rivista() = default;
    string getCategoria() const;
    int getNumero() const;
    string getCadenza() const;
    void setCategoria(const string& newCategory);
    void setNumero(const int& newNumber);
    void setCadenza(const string& newFrequency);
    void accept(Visitor *visitor) override;

private:
    string categoria;
    int numero;
    string cadenza;

};


#endif
