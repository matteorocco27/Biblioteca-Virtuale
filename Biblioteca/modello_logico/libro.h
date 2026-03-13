#ifndef libro_h
#define libro_h

#include "articolo.h"
#include <string>
using std::string;


class Libro: public Articolo {
public:
    Libro(string classe, string title, int year, string author, double price, string image, string publisher, int volumes, bool digital);
    virtual ~Libro() = default;
    string getEditore() const;
    int getVolumi() const;
    bool getDigitale() const;
    void setEditore(const string& newPublisher);
    void setVolumi(const int& newVolumes);
    void setDigitale(const bool& newDigital);
    void accept(Visitor *visitor) override;

private:
    string editore;
    int volumi;
    bool digitale;
};


#endif
