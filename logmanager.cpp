#include "logmanager.h"

#include <QDir>
#include <QStandardPaths>
#include <QTextStream>
#include <QCoreApplication>
#include <QThread>
#include <QFileInfo>
#include <QDebug>
#include <QStringConverter>

static LogManager *g_logManager = nullptr;

LogManager &LogManager::instance()
{
    static LogManager s_instance;
    return s_instance;
}

LogManager::LogManager(QObject *parent)
    : QObject(parent)
{
}

LogManager::~LogManager()
{
    shutdown();
}

void LogManager::initialize(const QString &customLogDir)
{
    QMutexLocker locker(&m_mutex);

    m_logDir = resolveLogDir(customLogDir);
    QDir().mkpath(m_logDir);
    m_baseName = buildBaseFileName();

    ensureLogFile();

    g_logManager = this; // for static handler to access
    qInstallMessageHandler(&LogManager::messageHandler);
}

void LogManager::shutdown()
{
    QMutexLocker locker(&m_mutex);
    if (m_file.isOpen()) {
        m_file.flush();
        m_file.close();
    }
}

QString LogManager::currentLogFilePath() const
{
    QMutexLocker locker(&m_mutex);
    return m_file.fileName();
}

void LogManager::setMaxFileSize(qint64 bytes)
{
    QMutexLocker locker(&m_mutex);
    m_maxFileSizeBytes = bytes > 0 ? bytes : m_maxFileSizeBytes;
}

void LogManager::setMirrorToConsole(bool enabled)
{
    QMutexLocker locker(&m_mutex);
    m_mirrorToConsole = enabled;
}

void LogManager::messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    if (!g_logManager) {
        fprintf(stderr, "[LogManager not initialized] %s\n", msg.toLocal8Bit().constData());
        return;
    }
    g_logManager->writeLine(type, context, msg);
}

QString LogManager::ensureLogFile()
{
    // Create or rotate log file when needed
    if (!m_file.isOpen()) {
        QString candidate = QString("%1/%2.log").arg(m_logDir, m_baseName);
        m_file.setFileName(candidate);
        m_file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
        return candidate;
    }

    if (m_file.size() >= m_maxFileSizeBytes) {
        m_file.flush();
        m_file.close();

        // Find next index suffix
        int index = 1;
        QString candidate;
        do {
            candidate = QString("%1/%2_%3.log").arg(m_logDir, m_baseName).arg(index);
            index++;
        } while (QFileInfo::exists(candidate));

        m_file.setFileName(candidate);
        m_file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text);
        return candidate;
    }

    return m_file.fileName();
}

QString LogManager::resolveLogDir(const QString &customLogDir) const
{
    if (!customLogDir.isEmpty()) return customLogDir;

    // Use standard writable app data location: e.g., %APPDATA%/ClockWidget/logs
    const QString base = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return base + "/logs";
}

QString LogManager::buildBaseFileName() const
{
    const QString appName = QCoreApplication::applicationName().isEmpty()
            ? QStringLiteral("ClockWidget")
            : QCoreApplication::applicationName();
    const QString date = QDate::currentDate().toString("yyyy-MM-dd");
    return QString("%1_%2").arg(appName, date);
}

QString LogManager::levelToString(QtMsgType type) const
{
    switch (type) {
    case QtDebugMsg: return "DEBUG";
    case QtInfoMsg: return "INFO";
    case QtWarningMsg: return "WARN";
    case QtCriticalMsg: return "ERROR";
    case QtFatalMsg: return "FATAL";
    }
    return "LOG";
}

void LogManager::writeLine(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    QMutexLocker locker(&m_mutex);

    ensureLogFile();

    const QString time = QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss.zzz");
    const QString thread = QString::number(reinterpret_cast<quintptr>(QThread::currentThreadId()), 16);
    const QString level = levelToString(type);

    QString contextInfo;
    if (context.file && context.line > 0) {
        contextInfo = QStringLiteral(" (%1:%2)").arg(QString::fromUtf8(context.file)).arg(context.line);
    }

    const QString line = QString("[%1] [%2] [T%3]%4 %5\n")
            .arg(time, level, thread, contextInfo, msg);

    if (m_file.isOpen()) {
        QTextStream out(&m_file);
        out.setEncoding(QStringConverter::Utf8);
        out << line;
        m_file.flush();
    }

    if (m_mirrorToConsole) {
        fprintf(stderr, "%s", line.toLocal8Bit().constData());
        fflush(stderr);
    }

    if (type == QtFatalMsg) {
        abort();
    }
}


