#include "sqlitedbmanager.h"

#include <QCoreApplication>
#include <QDebug>
#include <QFile>

SqliteDBManager::SqliteDBManager() {}

SqliteDBManager::~SqliteDBManager() {
    closeDataBase();
}

void SqliteDBManager::connectToDataBase() {
    databasePath = QCoreApplication::applicationDirPath() + "/" + DATABASE_NAME;

    if (!QFile(databasePath).exists()) {
        qDebug() << "Database file not found. Creating new database at:" << databasePath;
        restoreDataBase();
    } else {
        qDebug() << "Opening existing database at:" << databasePath;
        if (openDataBase()) {
            createTables();
        }
    }
}

bool SqliteDBManager::restoreDataBase() {
    if (openDataBase()) {
        if (!createTables()) {
            return false;
        }
        return true;
    }
    qDebug() << "Failed to restore the database:" << db.lastError().text();
    return false;
}

bool SqliteDBManager::openDataBase() {
    if (QSqlDatabase::contains(DATABASE_HOSTNAME)) {
        db = QSqlDatabase::database(DATABASE_HOSTNAME);
    } else {
        db = QSqlDatabase::addDatabase("QSQLITE", DATABASE_HOSTNAME);
        db.setHostName(DATABASE_HOSTNAME);
        db.setDatabaseName(databasePath);
    }

    if (!db.isOpen() && !db.open()) {
        qDebug() << "Database connection failed:" << db.lastError().text();
        return false;
    }

    qDebug() << "Connected to database:" << db.databaseName();
    return true;
}

void SqliteDBManager::closeDataBase() {
    if (db.isOpen()) {
        db.close();
        qDebug() << "Database connection closed.";
    }
}

QSqlDatabase SqliteDBManager::getDB() {
    return db;
}

bool SqliteDBManager::createTables() {
    if (!db.isOpen()) {
        qDebug() << "Cannot create tables: database is not open.";
        return false;
    }

    QSqlQuery query(db);

    const QString createPatientsSql =
        "CREATE TABLE IF NOT EXISTS " TABLE_PATIENTS " ("
        TABLE_PATIENTS_DB_ID " INTEGER PRIMARY KEY AUTOINCREMENT, "
        TABLE_PATIENTS_ID " INTEGER NOT NULL, "
        TABLE_PATIENTS_SURNAME " VARCHAR(255) NOT NULL, "
        TABLE_PATIENTS_NAME " VARCHAR(255) NOT NULL, "
        TABLE_PATIENTS_PATRONYMIC " VARCHAR(255) NOT NULL, "
        TABLE_PATIENTS_ADDRESS " VARCHAR(255) NOT NULL, "
        TABLE_PATIENTS_PHONE " VARCHAR(64) NOT NULL, "
        TABLE_PATIENTS_CARD " INTEGER NOT NULL, "
        TABLE_PATIENTS_DIAGNOSIS " VARCHAR(255) NOT NULL"
        ")";

    if (!query.exec(createPatientsSql)) {
        qDebug() << "Error creating table " TABLE_PATIENTS ":" << query.lastError().text();
        return false;
    }

    const QString createDoctorsSql =
        "CREATE TABLE IF NOT EXISTS " TABLE_DOCTORS " ("
        TABLE_DOCTORS_DB_ID " INTEGER PRIMARY KEY AUTOINCREMENT, "
        TABLE_DOCTORS_ID " INTEGER NOT NULL, "
        TABLE_DOCTORS_SURNAME " VARCHAR(255) NOT NULL, "
        TABLE_DOCTORS_NAME " VARCHAR(255) NOT NULL, "
        TABLE_DOCTORS_PATRONYMIC " VARCHAR(255) NOT NULL, "
        TABLE_DOCTORS_ADDRESS " VARCHAR(255) NOT NULL, "
        TABLE_DOCTORS_PHONE " VARCHAR(64) NOT NULL, "
        TABLE_DOCTORS_SPEC " VARCHAR(255) NOT NULL, "
        TABLE_DOCTORS_EXP " INTEGER NOT NULL"
        ")";

    if (!query.exec(createDoctorsSql)) {
        qDebug() << "Error creating table " TABLE_DOCTORS ":" << query.lastError().text();
        return false;
    }

    qDebug() << "Tables verified/created successfully.";
    return true;
}

bool SqliteDBManager::inserIntoTable(const Patient& object) {
    if (!db.isOpen()) {
        qDebug() << "Cannot insert Patient: database is not open.";
        return false;
    }

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO " TABLE_PATIENTS " ("
        TABLE_PATIENTS_ID ", "
        TABLE_PATIENTS_SURNAME ", "
        TABLE_PATIENTS_NAME ", "
        TABLE_PATIENTS_PATRONYMIC ", "
        TABLE_PATIENTS_ADDRESS ", "
        TABLE_PATIENTS_PHONE ", "
        TABLE_PATIENTS_CARD ", "
        TABLE_PATIENTS_DIAGNOSIS
        ") VALUES ("
        ":id, :surname, :name, :patronymic, :address, :phone, :card, :diagnosis"
        ")"
    );

    query.bindValue(":id", object.getId());
    query.bindValue(":surname", QString::fromStdString(object.getSurname()));
    query.bindValue(":name", QString::fromStdString(object.getName()));
    query.bindValue(":patronymic", QString::fromStdString(object.getPatronymic()));
    query.bindValue(":address", QString::fromStdString(object.getAddress()));
    query.bindValue(":phone", QString::fromStdString(object.getPhone()));
    query.bindValue(":card", object.getMedicalCardNumber());
    query.bindValue(":diagnosis", QString::fromStdString(object.getDiagnosis()));

    if (!query.exec()) {
        qDebug() << "Error inserting into " TABLE_PATIENTS ":" << query.lastError().text();
        return false;
    }

    return true;
}

bool SqliteDBManager::inserIntoTable(const Doctor& object) {
    if (!db.isOpen()) {
        qDebug() << "Cannot insert Doctor: database is not open.";
        return false;
    }

    QSqlQuery query(db);
    query.prepare(
        "INSERT INTO " TABLE_DOCTORS " ("
        TABLE_DOCTORS_ID ", "
        TABLE_DOCTORS_SURNAME ", "
        TABLE_DOCTORS_NAME ", "
        TABLE_DOCTORS_PATRONYMIC ", "
        TABLE_DOCTORS_ADDRESS ", "
        TABLE_DOCTORS_PHONE ", "
        TABLE_DOCTORS_SPEC ", "
        TABLE_DOCTORS_EXP
        ") VALUES ("
        ":id, :surname, :name, :patronymic, :address, :phone, :specialization, :experience"
        ")"
    );

    query.bindValue(":id", object.getId());
    query.bindValue(":surname", QString::fromStdString(object.getSurname()));
    query.bindValue(":name", QString::fromStdString(object.getName()));
    query.bindValue(":patronymic", QString::fromStdString(object.getPatronymic()));
    query.bindValue(":address", QString::fromStdString(object.getAddress()));
    query.bindValue(":phone", QString::fromStdString(object.getPhone()));
    query.bindValue(":specialization", QString::fromStdString(object.getSpecialization()));
    query.bindValue(":experience", object.getExperience());

    if (!query.exec()) {
        qDebug() << "Error inserting into " TABLE_DOCTORS ":" << query.lastError().text();
        return false;
    }

    return true;
}
