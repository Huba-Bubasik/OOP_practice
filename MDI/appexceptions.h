#ifndef APPEXCEPTIONS_H
#define APPEXCEPTIONS_H

#include <QString>
#include <stdexcept>
#include <string>

// Виняток для помилок валідації користувацького вводу
class ValidationException : public std::invalid_argument {
public:
    explicit ValidationException(const char* message)
        : std::invalid_argument(message ? message : "") {}

    explicit ValidationException(const QString& message)
        : std::invalid_argument(message.toUtf8().constData()) {}

    explicit ValidationException(const std::string& message)
        : std::invalid_argument(message) {}
};

// Виняток для помилок роботи з локальною базою даних SQLite
class DatabaseException : public std::runtime_error {
public:
    explicit DatabaseException(const char* message)
        : std::runtime_error(message ? message : "") {}

    explicit DatabaseException(const QString& message)
        : std::runtime_error(message.toUtf8().constData()) {}

    explicit DatabaseException(const std::string& message)
        : std::runtime_error(message) {}
};

#endif // APPEXCEPTIONS_H
