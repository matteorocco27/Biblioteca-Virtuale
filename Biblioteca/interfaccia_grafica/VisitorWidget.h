#ifndef VISITORWIDGET_H
#define VISITORWIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include "modello_logico/visitor.h"

class Articolo;

class VisitorWidget : public Visitor
{

private:
    QWidget *widget;
    QGridLayout *layout;

public:
    VisitorWidget();
    QWidget* getWidget() const;
    void visit(Libro *libro) override;
    void visit(Rivista *rivista) override;
    void visit(Cd *cd) override;
    void visit(Dvd *dvd) override;
    void visit(Articolo *articolo);
};

#endif // VISITORWIDGET_H
