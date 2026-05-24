#include "subventana_salir.h"
#include "ui_subventana_salir.h"


subventana_salir::subventana_salir(QWidget *parent):QWidget(parent),
    ui(new Ui::subventana_salir)
{
    //Ajustes de la subventana
    ui->setupUi(this);
    setWindowTitle("¿Salir?");
    resize(300, 100);

}

subventana_salir::~subventana_salir()
{
    delete ui;
}

void subventana_salir::on_pushButton_clicked()
{
    //Botón que sale del programa
    exit(0);
}

void subventana_salir::on_pushButton_2_clicked()
{
    //Botón que cierra una subventana
    this->close();
}

