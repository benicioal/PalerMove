#ifndef SUBVENTANA_EMPEZAR_H
#define SUBVENTANA_EMPEZAR_H

#include <QWidget>

namespace Ui {
class subventana_empezar;
}

class subventana_empezar : public QWidget
{
    Q_OBJECT

public:
    explicit subventana_empezar(QWidget *parent = nullptr);
    ~subventana_empezar();



private slots:
    //Funciones en la subventana
    void on_pushButton_2_clicked();
    void cargarComboBoxCalles(); // Añadir esta línea
    void on_pushButton_Combinaciones_clicked();
    void on_tableView_2_doubleClicked(const QModelIndex &index);

    void on_pushButton_Favoritos_clicked();

private:
    Ui::subventana_empezar *ui;
    void on_pushButton_clicked();
    void enviarDatoABaseDeDatos(const QString &dato);
};

#endif // SUBVENTANA_EMPEZAR_H
