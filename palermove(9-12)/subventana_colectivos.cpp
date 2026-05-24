#include "subventana_colectivos.h"
#include "ui_subventana_colectivos.h"
//Includes necesarios para el funcionamiento de la base de datos y del botón
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSqlDatabase>
#include <QTableView>
#include <QDebug>
#include <QMessageBox>
#include <QSqlError>

subventana_colectivos::subventana_colectivos(QWidget *parent):QWidget(parent),
    ui(new Ui::subventana_colectivos)
{
    //Ajustes de la subventana
    ui->setupUi(this);
    setWindowTitle("Colectivos");
    resize(400, 400);
    //Configuración y apertura de la base de datos
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    if(!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;  //Salir si no se pudo abrir la base de datos
    }

    qDebug() << "Botón tocado";
    qDebug() << "Base de datos abierta correctamente";

    //Crear el modelo de consulta
    QSqlQueryModel *consultaDB1 = new QSqlQueryModel(this);  //Asociar el modelo a 'this' para evitar pérdidas de memoria
    consultaDB1->setQuery("SELECT numeroLinea FROM Paradas");

    //Verificar si la consulta fue exitosa
    if (consultaDB1->lastError().isValid())
    {
        qDebug() << "Error en la consulta:" << consultaDB1->lastError().text();
    }
    else
    {
        //Configurar el modelo en el QTableView
        ui->tableView->setModel(consultaDB1);
        ui->tableView->resizeColumnsToContents();
        ui->tableView->verticalHeader()->setVisible(false);
        ui->tableView->horizontalHeader()->setVisible(false);
        qDebug() << "Consulta realizada y visualización actualizada";
    }

    db.close();  //Cerrar la base de datos después de la consulta
    QSqlDatabase::removeDatabase("QSQLITE");  // Limpiar conexión de base de datos

}

subventana_colectivos::~subventana_colectivos()
{
    delete ui;
}
