#ifndef SUBVENTANA_REGISTRO_H
#define SUBVENTANA_REGISTRO_H

#include <QWidget>

namespace Ui {
class subventana_registro;
}

class subventana_registro : public QWidget
{
    Q_OBJECT

public:
    explicit subventana_registro(QWidget *parent = nullptr);
    ~subventana_registro();

private slots:
    void on_pushButton_clicked();

private:
    Ui::subventana_registro *ui;
};

#endif // SUBVENTANA_REGISTRO_H
