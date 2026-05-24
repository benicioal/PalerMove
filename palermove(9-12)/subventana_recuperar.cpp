#include "subventana_recuperar.h"
#include "ui_subventana_recuperar.h"

#include "QSqlDatabase"
#include "QMessageBox"
#include "QSqlQuery"
#include "QSqlError"


subventana_recuperar::subventana_recuperar(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::subventana_recuperar)
{
    ui->setupUi(this);
}

subventana_recuperar::~subventana_recuperar()
{
    delete ui;
}

void subventana_recuperar::on_pushButton_clicked()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    if (!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;
    }

    // Capturar los datos de los lineEdit
    QString nombre = ui->lineEdit_2->text();
    QString apellido = ui->lineEdit_3->text();
    QString color = ui->lineEdit_8->text();
    QString numero = ui->lineEdit_9->text();
    QString pelicula = ui->lineEdit_10->text();


    // Validar campos obligatorios
    if (nombre.isEmpty() || apellido.isEmpty() || color.isEmpty() || numero.isEmpty() || pelicula.isEmpty())
    {
        QMessageBox::warning(this, "Advertencia", "Por favor, completa todos los campos obligatorios.");
        db.close();
        return;
    }

    // Consulta para insertar el dato en la tabla usuarios
    QSqlQuery query(db);
    query.prepare("SELECT contraUsuario FROM usuarios WHERE nombreUsuario = :nombre AND apellidoUsuario = :apellido AND colorUsuario = :color AND numeroUsuario = :numero AND peliculaUsuario = :pelicula");
    query.bindValue(":nombre", nombre);
    query.bindValue(":apellido", apellido);
    query.bindValue(":color", color);
    query.bindValue(":numero", numero);
    query.bindValue(":pelicula", pelicula);


    // Ejecutar la consulta
    if (!query.exec())
    {
        qDebug() << "Error al ejecutar la consulta. Error:" << query.lastError().text();
    }
    else
    {
        if (!query.next()) {
            qDebug() << "No se encontraron resultados.";
        }
        else
        {

            QString contrasena = query.value(0).toString();
            ui->lineEdit->setText(contrasena);
            QMessageBox::information(this, "Éxito", "Usuario encontrado.");
            qDebug() << "Contraseña encontrada:" << contrasena;

        }
    }
    qDebug() << "Nombre:" << nombre;
    qDebug() << "Apellido:" << apellido;
    qDebug() << "Color:" << color;
    qDebug() << "Número:" << numero;
    qDebug() << "Pelicula:" << pelicula;

    // Cerrar la conexión de la base de datos
    db.close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
}

