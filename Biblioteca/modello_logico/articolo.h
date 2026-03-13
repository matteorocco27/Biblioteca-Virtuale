#ifndef articolo_h
#define articolo_h

#include "visitor.h"
#include <string>
using std::string;

class Articolo {
public:
    Articolo(string classe, string title, int year, string author, double price, string image);
    virtual ~Articolo() = default;
    string getClasse() const;
    string getTitolo() const;
    int getAnno() const;
    string getAutore() const;
    double getPrezzo() const;
    string getImmagine() const;
    void setClasse(const string& newClasse);
    void setTitolo(const string& newTitle);
    void setAnno(const int& newYear);
    void setAutore(const string& newAuthor);
    void setPrezzo(const double& newPrice);
    void setImmagine(const string& newImage);
    virtual void accept(Visitor *visitor) = 0;

private:
    string classe;
    string titolo;
    int anno;
    string autore;
    double prezzo;
    string immagine;

};

#endif
