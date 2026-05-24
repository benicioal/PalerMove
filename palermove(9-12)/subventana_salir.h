#ifndef SUBVENTANA_SALIR_H
#define SUBVENTANA_SALIR_H

#include <QWidget>

namespace Ui {
class subventana_salir;
}

class subventana_salir : public QWidget
{
    Q_OBJECT

public:
    explicit subventana_salir(QWidget *parent = nullptr);
    ~subventana_salir();


private slots:
    //Funciones en la subventana
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::subventana_salir *ui;
    void on_pushButton_3_clicked();
};

#endif // SUBVENTANA_SALIR_H
