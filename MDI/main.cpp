#include "mainwindow.h"
#include "logger.h"
#include "appexceptions.h"

#include <QApplication>
#include <QDebug>
#include <QMessageBox>
#include <new>
#include <stdexcept>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    // Підключення логування повідомлень Qt у файл logfile.txt
    Logger::init();
    qInfo() << "=== Application started. Log file:" << Logger::logFilePath() << "===";

    int exitCode = 0;

    try {
        MainWindow w;
        w.show();
        exitCode = a.exec();
    } catch (const std::bad_alloc& e) {
        qFatal("Fatal memory allocation error (std::bad_alloc): %s", e.what());
    } catch (const DatabaseException& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "Unhandled DatabaseException in main():" << err;
        QMessageBox::critical(nullptr, "Критична помилка БД",
                              "Виникла критична помилка бази даних:\n" + err);
        exitCode = 1;
    } catch (const std::exception& e) {
        const QString err = QString::fromUtf8(e.what());
        qCritical() << "Unhandled std::exception in main():" << err;
        QMessageBox::critical(nullptr, "Критична помилка",
                              "Необроблена помилка виконання програми:\n" + err);
        exitCode = 1;
    } catch (...) {
        qFatal("Unhandled unknown exception occurred in main().");
    }

    qInfo() << "=== Application finished with exit code:" << exitCode << "===";
    Logger::shutdown();
    return exitCode;
}
