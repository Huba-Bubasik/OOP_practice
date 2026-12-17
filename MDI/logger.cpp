#include "logger.h"

#include <QCoreApplication>
#include <QDateTime>
#include <QFile>
#include <QFileInfo>
#include <QMutex>
#include <QMutexLocker>
#include <QTextStream>
#include <cstdio>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QStringConverter>
#endif

namespace {
QMutex g_logMutex;
QString g_logFilePath;
bool g_initialized = false;
}

void Logger::init() {
    QMutexLocker locker(&g_logMutex);
    g_logFilePath = QCoreApplication::applicationDirPath() + "/" + LOG_FILE_NAME;
    g_initialized = true;
    qInstallMessageHandler(&Logger::customMessageHandler);
}

void Logger::shutdown() {
    QMutexLocker locker(&g_logMutex);
    qInstallMessageHandler(nullptr);
    g_initialized = false;
}

QString Logger::logFilePath() {
    QMutexLocker locker(&g_logMutex);
    if (!g_logFilePath.isEmpty()) {
        return g_logFilePath;
    }
    return QCoreApplication::applicationDirPath() + "/" + LOG_FILE_NAME;
}

void Logger::customMessageHandler(QtMsgType type,
                                  const QMessageLogContext& context,
                                  const QString& msg) {
    QMutexLocker locker(&g_logMutex);

    const QString timestamp =
        QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");

    QString level;
    switch (type) {
    case QtDebugMsg:
        level = "DEBUG";
        break;
    case QtInfoMsg:
        level = "INFO";
        break;
    case QtWarningMsg:
        level = "WARNING";
        break;
    case QtCriticalMsg:
        level = "CRITICAL";
        break;
    case QtFatalMsg:
        level = "FATAL";
        break;
    }

    QString location;
    if (context.file != nullptr) {
        const QString fileName = QFileInfo(QString::fromUtf8(context.file)).fileName();
        const QString funcName = (context.function != nullptr)
                                     ? QString::fromUtf8(context.function)
                                     : QString();
        location = QString(" (%1:%2%3)")
                       .arg(fileName)
                       .arg(context.line)
                       .arg(funcName.isEmpty() ? QString() : ", " + funcName);
    }

    const QString formattedLine =
        QString("[%1] [%2] %3%4").arg(timestamp, level, msg, location);

    // Запис повідомлення у файл logfile.txt
    const QString path = g_initialized
                             ? g_logFilePath
                             : (QCoreApplication::applicationDirPath() + "/" + LOG_FILE_NAME);
    QFile logFile(path);
    if (logFile.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream stream(&logFile);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        stream.setEncoding(QStringConverter::Utf8);
#else
        stream.setCodec("UTF-8");
#endif
#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
        stream << formattedLine << Qt::endl;
#else
        stream << formattedLine << endl;
#endif
        logFile.flush();
        logFile.close();
    }

    // Дублювання у stderr для перегляду у вікні виведення Qt Creator
    const QByteArray localBytes = formattedLine.toLocal8Bit();
    std::fprintf(stderr, "%s\n", localBytes.constData());
    std::fflush(stderr);
}
