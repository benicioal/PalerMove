#include "subventana_registro.h"
#include "ui_subventana_registro.h"
#include "QSqlDatabase"
#include "QMessageBox"
#include "QSqlQuery"
#include "QSqlError"
#include <QRegularExpression>
#include <QRegularExpressionValidator>

subventana_registro::subventana_registro(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::subventana_registro)
{
    ui->setupUi(this);
    QRegularExpression letras("^[a-zA-Z]+$");
    QRegularExpressionValidator *validador = new QRegularExpressionValidator(letras, this);
    ui->lineEdit->setValidator(validador);
    ui->lineEdit_2->setValidator(validador);
}

subventana_registro::~subventana_registro()
{
    delete ui;
}

void subventana_registro::on_pushButton_clicked()
{
    // Conectar a la base de datos
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    if (!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;
    }

    // Capturar los datos de los lineEdit
    QString nombre = ui->lineEdit->text();
    QString apellido = ui->lineEdit_2->text();
    QString contrasena = ui->lineEdit_3->text();
    QString colorFavorito = ui->lineEdit_6->text();
    QString numeroFavorito = ui->lineEdit_5->text();
    QString peliculaFavorita = ui->lineEdit_4->text();

    // Validar campos obligatorios
    if (nombre.isEmpty() || apellido.isEmpty() || contrasena.isEmpty())
    {
        QMessageBox::warning(this, "Advertencia", "Por favor, completa todos los campos obligatorios.");
        db.close();
        return;
    }



    // Consulta para insertar el dato en la tabla usuarios
    QSqlQuery query(db);
    query.prepare("INSERT INTO usuarios (nombreUsuario, apellidoUsuario, contraUsuario, colorUsuario, numeroUsuario, peliculaUsuario) "
                  "VALUES (:nombre, :apellido, :contrasena, :color, :numero, :pelicula)");
    query.bindValue(":nombre", nombre);
    query.bindValue(":apellido", apellido);
    query.bindValue(":contrasena", contrasena);
    query.bindValue(":color", colorFavorito);
    query.bindValue(":numero", numeroFavorito);
    query.bindValue(":pelicula", peliculaFavorita);


    // Ejecutar la consulta
    if (!query.exec())
    {
        qDebug() << "Error al insertar los datos:" << query.lastError().text();
        QMessageBox::critical(this, "Error", "No se pudo guardar el usuario: " + query.lastError().text());
    }
    else
    {
        qDebug() << "Usuario insertado correctamente en la base de datos.";
        QMessageBox::information(this, "Éxito", "Usuario registrado correctamente.");
    }

    // Cerrar la conexión de la base de datos
    db.close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);

    this->close();
}

