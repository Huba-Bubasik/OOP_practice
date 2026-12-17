#include "sqlitedbmanager.h"
#include "appexceptions.h"

#include <QCoreApplication>
#include <QDebug>
#include <QFile>
#include <QSqlError>
#include <stdexcept>

SqliteDBManager::SqliteDBManager() {}

SqliteDBManager::~SqliteDBManager() {
    closeDataBase();
}

void SqliteDBManager::connectToDataBase() {
    try {
        databasePath = QCoreApplication::applicationDirPath() + "/" + DATABASE_NAME;

        if (!QFile(databasePath).exists()) {
            qWarning() << "Database file not found. Attempting to create new database at:"
                       << databasePath;
            if (!restoreDataBase()) {
                throw DatabaseException("Не вдалося створити та ініціалізувати нову базу даних.");
            }
        } else {
            qInfo() << "Opening existing database at:" << databasePath;
            if (!openDataBase()) {
                throw DatabaseException("Не вдалося відкрити існуючу базу даних SQLite.");
            }
            if (!createTables()) {
                throw DatabaseException("Не вдалося перевірити або створити таблиці у базі даних.");
            }
        }
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in connectToDataBase():" << QString::fromUtf8(e.what());
    } catch (const std::exception& e) {
        qCritical() << "std::exception in connectToDataBase():" << QString::fromUtf8(e.what());
    } catch (...) {
        qCritical() << "Unknown exception in connectToDataBase().";
    }
}

bool SqliteDBManager::restoreDataBase() {
    try {
        if (!openDataBase()) {
            throw DatabaseException("Не вдалося відкрити файл БД для відновлення: " +
                                    db.lastError().text());
        }
        if (!createTables()) {
            throw DatabaseException("Помилка створення таблиць під час відновлення БД.");
        }
        qInfo() << "Database restored and tables created successfully.";
        return true;
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in restoreDataBase():" << QString::fromUtf8(e.what());
        return false;
    } catch (const std::exception& e) {
        qCritical() << "std::exception in restoreDataBase():" << QString::fromUtf8(e.what());
        return false;
    } catch (...) {
        qCritical() << "Unknown exception in restoreDataBase().";
        return false;
    }
}

bool SqliteDBManager::openDataBase() {
    try {
        if (QSqlDatabase::contains(DATABASE_HOSTNAME)) {
            db = QSqlDatabase::database(DATABASE_HOSTNAME);
        } else {
            db = QSqlDatabase::addDatabase("QSQLITE", DATABASE_HOSTNAME);
            db.setHostName(DATABASE_HOSTNAME);
            db.setDatabaseName(databasePath);
        }

        if (!db.isOpen() && !db.open()) {
            throw DatabaseException("Помилка відкриття SQLite: " + db.lastError().text());
        }

        qInfo() << "Connected to database:" << db.databaseName();
        return true;
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in openDataBase():" << QString::fromUtf8(e.what());
        return false;
    } catch (const std::exception& e) {
        qCritical() << "std::exception in openDataBase():" << QString::fromUtf8(e.what());
        return false;
    } catch (...) {
        qCritical() << "Unknown exception in openDataBase().";
        return false;
    }
}

void SqliteDBManager::closeDataBase() {
    try {
        if (db.isOpen()) {
            db.close();
            qInfo() << "Database connection closed.";
        }
    } catch (const std::exception& e) {
        qWarning() << "std::exception in closeDataBase():" << QString::fromUtf8(e.what());
    } catch (...) {
        qWarning() << "Unknown exception in closeDataBase().";
    }
}

QSqlDatabase SqliteDBManager::getDB() {
    return db;
}

bool SqliteDBManager::createTables() {
    try {
        if (!db.isOpen()) {
            throw DatabaseException("Неможливо створити таблиці: база даних не відкрита.");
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
            throw DatabaseException("Помилка створення таблиці " TABLE_PATIENTS ": " +
                                    query.lastError().text());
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
            throw DatabaseException("Помилка створення таблиці " TABLE_DOCTORS ": " +
                                    query.lastError().text());
        }

        qDebug() << "Tables verified/created successfully.";
        return true;
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in createTables():" << QString::fromUtf8(e.what());
        return false;
    } catch (const std::exception& e) {
        qCritical() << "std::exception in createTables():" << QString::fromUtf8(e.what());
        return false;
    } catch (...) {
        qCritical() << "Unknown exception in createTables().";
        return false;
    }
}

bool SqliteDBManager::inserIntoTable(const Patient& object) {
    try {
        if (!db.isOpen()) {
            throw DatabaseException("Неможливо додати пацієнта: база даних не відкрита.");
        }
        if (object.getId() <= 0 || object.getMedicalCardNumber() <= 0) {
            throw std::invalid_argument(
                "Некоректні числові поля об'єкта Patient (ID або номер медкарти <= 0)."
            );
        }

        QSqlQuery query(db);
        if (!query.prepare(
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
            )) {
            throw DatabaseException("Помилка підготовки SQL-запиту для " TABLE_PATIENTS ": " +
                                    query.lastError().text());
        }

        query.bindValue(":id", object.getId());
        query.bindValue(":surname", QString::fromStdString(object.getSurname()));
        query.bindValue(":name", QString::fromStdString(object.getName()));
        query.bindValue(":patronymic", QString::fromStdString(object.getPatronymic()));
        query.bindValue(":address", QString::fromStdString(object.getAddress()));
        query.bindValue(":phone", QString::fromStdString(object.getPhone()));
        query.bindValue(":card", object.getMedicalCardNumber());
        query.bindValue(":diagnosis", QString::fromStdString(object.getDiagnosis()));

        if (!query.exec()) {
            throw DatabaseException("Помилка вставки запису в " TABLE_PATIENTS ": " +
                                    query.lastError().text());
        }

        qInfo() << "Inserted Patient into DB with ID:" << object.getId();
        return true;
    } catch (const std::invalid_argument& e) {
        qWarning() << "Validation error in inserIntoTable(Patient):" << QString::fromUtf8(e.what());
        return false;
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in inserIntoTable(Patient):" << QString::fromUtf8(e.what());
        return false;
    } catch (const std::exception& e) {
        qCritical() << "std::exception in inserIntoTable(Patient):" << QString::fromUtf8(e.what());
        return false;
    } catch (...) {
        qCritical() << "Unknown exception in inserIntoTable(Patient).";
        return false;
    }
}

bool SqliteDBManager::inserIntoTable(const Doctor& object) {
    try {
        if (!db.isOpen()) {
            throw DatabaseException("Неможливо додати лікаря: база даних не відкрита.");
        }
        if (object.getId() <= 0 || object.getExperience() < 0) {
            throw std::invalid_argument(
                "Некоректні числові поля об'єкта Doctor (ID <= 0 або стаж < 0)."
            );
        }

        QSqlQuery query(db);
        if (!query.prepare(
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
            )) {
            throw DatabaseException("Помилка підготовки SQL-запиту для " TABLE_DOCTORS ": " +
                                    query.lastError().text());
        }

        query.bindValue(":id", object.getId());
        query.bindValue(":surname", QString::fromStdString(object.getSurname()));
        query.bindValue(":name", QString::fromStdString(object.getName()));
        query.bindValue(":patronymic", QString::fromStdString(object.getPatronymic()));
        query.bindValue(":address", QString::fromStdString(object.getAddress()));
        query.bindValue(":phone", QString::fromStdString(object.getPhone()));
        query.bindValue(":specialization", QString::fromStdString(object.getSpecialization()));
        query.bindValue(":experience", object.getExperience());

        if (!query.exec()) {
            throw DatabaseException("Помилка вставки запису в " TABLE_DOCTORS ": " +
                                    query.lastError().text());
        }

        qInfo() << "Inserted Doctor into DB with ID:" << object.getId();
        return true;
    } catch (const std::invalid_argument& e) {
        qWarning() << "Validation error in inserIntoTable(Doctor):" << QString::fromUtf8(e.what());
        return false;
    } catch (const DatabaseException& e) {
        qCritical() << "DatabaseException in inserIntoTable(Doctor):" << QString::fromUtf8(e.what());
        return false;
    } catch (const std::exception& e) {
        qCritical() << "std::exception in inserIntoTable(Doctor):" << QString::fromUtf8(e.what());
        return false;
    } catch (...) {
        qCritical() << "Unknown exception in inserIntoTable(Doctor).";
        return false;
    }
}
