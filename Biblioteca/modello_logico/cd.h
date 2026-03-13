#ifndef cd_h
#define cd_h

#include "articolo.h"
#include <string>
using std::string;


class Cd: public Articolo {
public:
    Cd(string classe, string title, int year, string author, double price, string image, int length, int tracks, string record_company);
    virtual ~Cd() = default;
    int getDurata() const;
    int getTracce() const;
    string getCasa() const;
    void setDurata(const int& newLength);
    void setTracce(const int& newTracks);
    void setCasa(const string& newRecord_company);
    void accept(Visitor *visitor) override;

private:
    int durata;
    int tracce;
    string casa_discografica;

};


#endif
