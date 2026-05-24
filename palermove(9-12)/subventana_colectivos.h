#ifndef SUBVENTANA_COLECTIVOS_H
#define SUBVENTANA_COLECTIVOS_H

#include <QWidget>

namespace Ui {
class subventana_colectivos;
}

class subventana_colectivos : public QWidget
{
    Q_OBJECT

public:
    explicit subventana_colectivos(QWidget *parent = nullptr);
    ~subventana_colectivos();


private slots:


private:
    Ui::subventana_colectivos *ui;

};

#endif // SUBVENTANA_COLECTIVOS_H
