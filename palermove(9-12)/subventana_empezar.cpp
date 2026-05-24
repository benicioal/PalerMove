#include "subventana_empezar.h"
#include "ui_subventana_empezar.h"
#include "mainwindow.h"
//Includes necesarios para el funcionamiento de la base de datos y del botón
#include "QSqlQuery"
#include "QSqlDatabase"
#include "QSqlQueryModel"
#include "QDebug"
#include "QSqlError"
#include "QMessageBox"
#include <QTableWidget>

subventana_empezar::subventana_empezar(QWidget *parent):QWidget(parent),
    ui(new Ui::subventana_empezar)
{
    //Ajustes de la subventana
    ui->setupUi(this);
    setWindowTitle("Empezar");

    // Cargar los comboBox al inicializar
    cargarComboBoxCalles();
}

subventana_empezar::~subventana_empezar()
{
    delete ui;
}

// Nuevo método para cargar las calles en los comboBox
void subventana_empezar::cargarComboBoxCalles()
{
    // Configuración de la base de datos
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    if(!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;
    }

    // Limpiar los comboBox antes de cargarlos
    ui->comboBox->clear();
    ui->comboBox_2->clear();

    // Consulta para obtener calles únicas
    QSqlQuery query;
    query.prepare("SELECT DISTINCT value FROM Paradas, json_each(nombreCalle) ORDER BY value");

    if(query.exec())
    {
        // Agregar las calles a ambos comboBox
        while(query.next())
        {
            QString calle = query.value(0).toString();
            ui->comboBox->addItem(calle);
            ui->comboBox_2->addItem(calle);
        }
    }
    else
    {
        qDebug() << "Error cargando calles:" << query.lastError();
    }

    db.close();
    QSqlDatabase::removeDatabase("QSQLITE");
}

void subventana_empezar::on_pushButton_2_clicked()
{
    //Configuración de la base de datos
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");
    if(!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;  // Salir si no se pudo abrir la base de datos
    }

    //Obtener los valores seleccionados en los comboBox
    QString calleInicio = ui->comboBox->currentText();
    QString calleDestino = ui->comboBox_2->currentText();
    qDebug() << "Calle Inicial:" << calleInicio;
    qDebug() << "Calle Destino:" << calleDestino;

    //Preparar la consulta
    QSqlQuery query_empezar;
    query_empezar.prepare("SELECT DISTINCT numeroLinea "
                          "FROM Paradas "
                          "WHERE :calleInicio IN (SELECT value FROM json_each(nombreCalle)) "
                          "AND :calleDestino IN (SELECT value FROM json_each(nombreCalle))");

    //Asignar los parámetros
    query_empezar.bindValue(":calleInicio", calleInicio);
    query_empezar.bindValue(":calleDestino", calleDestino);

    //Ejecutar la consulta
    if(query_empezar.exec())
    {
        //Crear un modelo para la tabla
        QSqlQueryModel *lineas_empezar = new QSqlQueryModel();
        lineas_empezar->setQuery(std::move(query_empezar));  //Usar std::move para evitar la advertencia

        //Verificar si el modelo tiene filas
        if (lineas_empezar->rowCount() == 0)
        {
            //Si no hay resultados, mostrar mensaje de error
            QMessageBox::information(this, "Sin resultados", "No existen líneas en Palermo con el recorrido seleccionado.");
        }
        else
        {
            //Si hay resultados, mostrar el modelo en el QTableView
            ui->tableView->setModel(lineas_empezar);
            ui->tableView->resizeColumnsToContents();
            ui->tableView->verticalHeader()->setVisible(false);
            ui->tableView->horizontalHeader()->setVisible(false);
        }
    }
    else
    {
        qDebug() << "Error en la consulta: " << query_empezar.lastError();
    }

    db.close(); // Cerrar la base de datos después de la consulta
    QSqlDatabase::removeDatabase("QSQLITE"); // Limpiar conexión de base de datos
}


void subventana_empezar::on_pushButton_Combinaciones_clicked()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");
    if (!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;
    }

    // Obtener los valores seleccionados en los comboBox
    QString calleInicio = ui->comboBox->currentText();
    QString calleDestino = ui->comboBox_2->currentText();
    qDebug() << "Calle Inicial:" << calleInicio;
    qDebug() << "Calle Destino:" << calleDestino;

    // Preparar la consulta para encontrar combinaciones de líneas
    QSqlQuery query_combinaciones(db);
    query_combinaciones.prepare(
        "WITH calles_p1 AS ("
        "    SELECT p1.numeroLinea AS lineaInicio, json_each.value AS calle "
        "    FROM Paradas p1, json_each(p1.nombreCalle)"
        "),"
        "calles_p2 AS ("
        "    SELECT p2.numeroLinea AS lineaDestino, json_each.value AS calle "
        "    FROM Paradas p2, json_each(p2.nombreCalle)"
        ")"
        "SELECT DISTINCT "
        "    'Te subís en la línea ' || p1.lineaInicio || ' en ' || p1.calle || "
        "    ', te bajas en ' || p1.calle || ' y te tomás la línea ' || p2.lineaDestino || "
        "    ' en ' || p2.calle || '.' AS combinacion "
        "FROM calles_p1 p1 "
        "JOIN calles_p2 p2 ON p1.calle = p2.calle "
        "WHERE p1.lineaInicio != p2.lineaDestino "
        "  AND p1.calle LIKE '%' || :calleInicio || '%' "
        "  AND p2.calle LIKE '%' || :calleDestino || '%';"
        );

    // Asignar valores a los parámetros nombrados
    query_combinaciones.bindValue(":calleInicio", calleInicio);
    query_combinaciones.bindValue(":calleDestino", calleDestino);

    // Ejecutar la consulta usando un QSqlQueryModel
    if (query_combinaciones.exec())
    {
        QSqlQueryModel *model = new QSqlQueryModel();
        model->setQuery(query_combinaciones);

        // Configurar el encabezado
        model->setHeaderData(0, Qt::Horizontal, "Combinaciones");

        // Verificar si hay resultados
        if (model->rowCount() == 0)
        {
            QMessageBox::information(this, "Sin combinaciones",
                                     "No se encontraron combinaciones de líneas entre las calles seleccionadas.");
            delete model;
        }
        else
        {
            // Mostrar los resultados en el QTableView
            ui->tableView_2->setModel(model);
            ui->tableView_2->resizeColumnsToContents();
            ui->tableView_2->verticalHeader()->setVisible(false);
            ui->tableView_2->horizontalHeader()->setVisible(false);
        }
    }
    else
    {
        qDebug() << "Error en la consulta de combinaciones: " << query_combinaciones.lastError().text();
        QMessageBox::critical(this, "Error", "No se pudo realizar la búsqueda de combinaciones: " + query_combinaciones.lastError().text());
    }

    // Cerrar y limpiar la base de datos
    db.close();
    QSqlDatabase::removeDatabase(QSqlDatabase::defaultConnection);
}


void subventana_empezar::enviarDatoABaseDeDatos(const QString &dato)
{
    // Conexión a la base de datos
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    QString nombre = MainWindow::globalnombre;
    QString apellido = MainWindow::globalapellido;

    if (!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;
    }

    // Consulta para insertar el dato en la tabla de favoritos
    QSqlQuery query;
    query.prepare("INSERT INTO favoritos (combinacionFavorita, nombreUsuario, apellidoUsuario) VALUES (:dato, :nombre, :apellido)");
    query.bindValue(":dato", dato);
    query.bindValue(":nombre", nombre);
    query.bindValue(":apellido", apellido);

    // Ejecutar la consulta
    if (!query.exec())
    {
        qDebug() << "Error al insertar el dato:" << query.lastError().text();
        QMessageBox::critical(this, "Error", "No se pudo guardar el dato en favoritos: " + query.lastError().text());
    }
    else
    {
        qDebug() << "Dato insertado correctamente en favoritos.";
        QMessageBox::information(this, "Éxito", "Dato guardado como favorito.");
    }

    // Cerrar la conexión de la base de datos
    db.close();
    QSqlDatabase::removeDatabase("QSQLITE");
}

void subventana_empezar::on_tableView_2_doubleClicked(const QModelIndex &index)
{
    QString datoSeleccionado = index.data().toString(); // Obtener el texto de la celda seleccionada
    enviarDatoABaseDeDatos(datoSeleccionado);
}



void subventana_empezar::on_pushButton_Favoritos_clicked()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("C:/Users/Benicio/Desktop/qt/palermove(3-12)/bd_palermo_nueva.db");

    if (!db.open())
    {
        QMessageBox::critical(this, "Error", "No se pudo abrir la base de datos.");
        return;  // Salir si no se pudo abrir la base de datos
    }

    // Crear el modelo de consulta
    QString nombre = MainWindow::globalnombre;
    QString apellido = MainWindow::globalapellido;

    // Crear una consulta SQL usando QSqlQuery
    QSqlQuery query(db);  // Crear el objeto QSqlQuery y pasarle la base de datos
    query.prepare("SELECT combinacionFavorita FROM Favoritos WHERE nombreUsuario = :nombre AND apellidoUsuario = :apellido");
    query.bindValue(":nombre", nombre);
    query.bindValue(":apellido", apellido);

    // Ejecutar la consulta
    if (!query.exec())
    {
        qDebug() << "Error en la consulta:" << query.lastError().text();
        QMessageBox::critical(this, "Error", "No se pudo realizar la consulta: " + query.lastError().text());
    }
    else
    {
        // Crear un modelo de consulta
        QSqlQueryModel *consultaDB2 = new QSqlQueryModel(this);  // Asociar el modelo a 'this' para evitar pérdidas de memoria
        consultaDB2->setQuery(query);  // Pasar la consulta ejecutada al modelo

        // Verificar si la consulta devolvió resultados
        if (consultaDB2->rowCount() > 0)
        {
            // Configurar el modelo en el QTableView
            ui->tableView_3->setModel(consultaDB2);
            ui->tableView_3->resizeColumnsToContents();
            ui->tableView_3->verticalHeader()->setVisible(false);
            ui->tableView_3->horizontalHeader()->setVisible(false);
            qDebug() << "Consulta realizada y visualización actualizada";
        }
        else
        {
            QMessageBox::information(this, "Sin resultados", "No se encontraron combinaciones favoritas para el usuario.");
        }
    }

    // Cerrar la base de datos después de la consulta
    db.close();
    QSqlDatabase::removeDatabase("QSQLITE");  // Limpiar la conexión de la base de datos
}
