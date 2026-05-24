#include "subventana_usuario.h"
#include "ui_subventana_usuario.h"
#include "subventana_recuperar.h"
#include "mainwindow.h"

#include "QSqlDatabase"
#include "QMessageBox"
#include "QSqlQuery"
#include "QSqlError"
#include <QRegularExpression>
#include <QRegularExpressionValidator>



subventana_usuario::subventana_usuario(QWidget *parent):QWidget(parent),
    ui(new Ui::subventana_usuario)
{
    //Ajustes de la subventana
    ui->setupUi(this);
    setWindowTitle("Usuario");
    QRegularExpression letras("^[a-zA-Z]+$");
    QRegularExpressionValidator *validador = new QRegularExpressionValidator(letras, this);
    ui->lineEdit->setValidator(validador);
    ui->lineEdit_2->setValidator(validador);

}

subventana_usuario::~subventana_usuario()
{
    delete ui;
    MainWindow *ventana = new MainWindow();
    ventana->setAttribute(Qt::WA_DeleteOnClose);
    ventana->show();
}

void subventana_usuario::on_pushButton_clicked()
{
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

    // Validar campos obligatorios
    if (nombre.isEmpty() || apellido.isEmpty() || contrasena.isEmpty())
    {
        QMessageBox::warning(this, "Advertencia", "Por favor, completa todos los campos obligatorios.");
        db.close();
        return;
    }

    // Consulta para insertar el dato en la tabla usuarios
    QSqlQuery query(db);
    query.prepare("SELECT * FROM usuarios WHERE nombreUsuario = :nombre AND apellidoUsuario = :apellido AND contraUsuario = :contrasena");
    query.bindValue(":nombre", nombre);
    query.bindValue(":apellido", apellido);
    query.bindValue(":contrasena", contrasena);

    // Ejecutar la consulta
    if(!query.exec() || !query.next())
    {
        qDebug() << "No se encontraron datos del usuario" << query.lastError().text();
        QMessageBox::critical(this, "Error", "No se pudo encontrar el usuario: " + query.lastError().text());
    }
    else
    {
        MainWindow::globalnombre = nombre;
        MainWindow::globalapellido = apellido;
        qDebug() << "Usuario encontrado correctamente en la base de datos.";
        QMessageBox::information(this, "Éxito", "Usuario encontrado.");
        this->close();
    }

    // Cerrar la conexión de la base de datos
    db.close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
    this->close();
}

void subventana_usuario::on_pushButton_3_clicked()
{
    subventana_recuperar *subventana6 = new subventana_recuperar();
    subventana6->setAttribute(Qt::WA_DeleteOnClose);
    subventana6->show();
}

