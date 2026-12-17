#ifndef SQLITEDBMANAGER_H
#define SQLITEDBMANAGER_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>

#include "patient.h"
#include "doctor.h"

#define DATABASE_HOSTNAME "MedicalHost"
#define DATABASE_NAME     "medical_db.sqlite"

#define TABLE_PATIENTS           "Patients"
#define TABLE_PATIENTS_DB_ID     "db_id"
#define TABLE_PATIENTS_ID        "id"
#define TABLE_PATIENTS_SURNAME   "surname"
#define TABLE_PATIENTS_NAME      "name"
#define TABLE_PATIENTS_PATRONYMIC "patronymic"
#define TABLE_PATIENTS_ADDRESS   "address"
#define TABLE_PATIENTS_PHONE     "phone"
#define TABLE_PATIENTS_CARD      "medical_card_number"
#define TABLE_PATIENTS_DIAGNOSIS "diagnosis"

#define TABLE_DOCTORS            "Doctors"
#define TABLE_DOCTORS_DB_ID      "db_id"
#define TABLE_DOCTORS_ID         "id"
#define TABLE_DOCTORS_SURNAME    "surname"
#define TABLE_DOCTORS_NAME       "name"
#define TABLE_DOCTORS_PATRONYMIC "patronymic"
#define TABLE_DOCTORS_ADDRESS    "address"
#define TABLE_DOCTORS_PHONE      "phone"
#define TABLE_DOCTORS_SPEC       "specialization"
#define TABLE_DOCTORS_EXP        "experience"

class SqliteDBManager {
public:
    SqliteDBManager();
    ~SqliteDBManager();

    void connectToDataBase();
    void closeDataBase();
    QSqlDatabase getDB();
    bool createTables();
    bool inserIntoTable(const Patient& object); // назва відповідає вимозі методички
    bool inserIntoTable(const Doctor& object);  // назва відповідає вимозі методички

private:
    bool openDataBase();
    bool restoreDataBase();

    QSqlDatabase db;
    QString databasePath;
};

#endif // SQLITEDBMANAGER_H
