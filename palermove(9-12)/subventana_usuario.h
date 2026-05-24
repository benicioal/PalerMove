#ifndef SUBVENTANA_USUARIO_H
#define SUBVENTANA_USUARIO_H

#include <QWidget>

namespace Ui {
class subventana_usuario;
}

class subventana_usuario : public QWidget
{
    Q_OBJECT

public:
    explicit subventana_usuario(QWidget *parent = nullptr);
    ~subventana_usuario();


private slots:


    void on_pushButton_clicked();

    void on_pushButton_3_clicked();

private:
    Ui::subventana_usuario *ui;

};

#endif // SUBVENTANA_USUARIO_H
