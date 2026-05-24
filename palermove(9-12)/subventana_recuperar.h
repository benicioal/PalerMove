#ifndef SUBVENTANA_RECUPERAR_H
#define SUBVENTANA_RECUPERAR_H

#include <QWidget>

namespace Ui {
class subventana_recuperar;
}

class subventana_recuperar : public QWidget
{
    Q_OBJECT

public:
    explicit subventana_recuperar(QWidget *parent = nullptr);
    ~subventana_recuperar();

private slots:
    void on_pushButton_clicked();

private:
    Ui::subventana_recuperar *ui;
};

#endif // SUBVENTANA_RECUPERAR_H
