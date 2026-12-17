#ifndef LOGGER_H
#define LOGGER_H

#include <QMessageLogContext>
#include <QString>
#include <QtGlobal>

#define LOG_FILE_NAME "logfile.txt"

class Logger {
public:
    static void init();
    static void shutdown();
    static QString logFilePath();

private:
    static void customMessageHandler(QtMsgType type,
                                     const QMessageLogContext& context,
                                     const QString& msg);
};

#endif // LOGGER_H
