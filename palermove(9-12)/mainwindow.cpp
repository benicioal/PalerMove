#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "subventana_empezar.h"
#include "subventana_colectivos.h"
#include "subventana_salir.h"
#include "subventana_usuario.h"
#include "subventana_registro.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QMessageBox>

QString MainWindow::globalnombre = "";
QString MainWindow::globalapellido = "";


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    abrirDB();
    if(globalnombre == "" && globalapellido == "")
    {
        ui->pushButton->setEnabled(false);
        ui->pushButton_3->setEnabled(false);
        ui->pushButton_4->setEnabled(false);
    }
    ui->label_2->setText(globalnombre);
    ui->label_3->setText(globalapellido);
}

MainWindow::~MainWindow()
{
    QSqlDatabase::database().close();
    delete ui;
}

void MainWindow::abrirDB()
{
    //Código para abrir la base de datos en SQLite
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    if(!db.open())
    {
        QMessageBox::critical(this,"Error","No se pudo abrir la base de datos.");

    }
}


void MainWindow::on_pushButton_clicked()
{
    //Código para crear subventanas (en este caso cuando tocamos un botón)
    subventana_empezar *subventana1 = new subventana_empezar();
    subventana1->setAttribute(Qt::WA_DeleteOnClose);
    subventana1->show();
}

void MainWindow::on_pushButton_4_clicked()
{
    subventana_colectivos *subventana2 = new subventana_colectivos();
    subventana2->setAttribute(Qt::WA_DeleteOnClose);
    subventana2->show();

}

void MainWindow::on_pushButton_3_clicked()
{
    subventana_salir *subventana3 = new subventana_salir();
    subventana3->setAttribute(Qt::WA_DeleteOnClose);
    subventana3->show();
}


void MainWindow::on_pushButton_2_clicked()
{
    this->close();
    subventana_usuario *subventana4 = new subventana_usuario();
    subventana4->setAttribute(Qt::WA_DeleteOnClose);
    subventana4->show();
    ui->pushButton->setEnabled(true);
    ui->pushButton_3->setEnabled(true);
    ui->pushButton_4->setEnabled(true);
}


void MainWindow::on_pushButton_5_clicked()
{
    subventana_registro *subventana5 = new subventana_registro();
    subventana5->setAttribute(Qt::WA_DeleteOnClose);
    subventana5->show();
}

