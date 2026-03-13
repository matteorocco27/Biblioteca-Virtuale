#ifndef visitor_h
#define visitor_h

class Libro;
class Rivista;
class Cd;
class Dvd;

class Visitor {
public:
    virtual ~Visitor() = default;
    virtual void visit(Libro *libro) = 0;
    virtual void visit(Rivista *rivista) = 0;
    virtual void visit(Cd *cd) = 0;
    virtual void visit(Dvd *dvd) = 0;


};

#endif