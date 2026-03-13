#ifndef dvd_h
#define dvd_h

#include "articolo.h"
#include <string>
using std::string;


class Dvd: public Articolo {
public:
    Dvd(string classe, string title, int year, string author, double price, string image, string director, string starring, string genre);
    virtual ~Dvd() = default;
    string getRegista() const;
    string getProtagonista() const;
    string getGenere() const;
    void setRegista(const string& newDirector);
    void setProtagonista(const string& newStarring);
    void setGenere(const string& newGenre);
    void accept(Visitor *visitor) override;

private:
    string regista;
    string protagonista;
    string genere;

};


#endif
