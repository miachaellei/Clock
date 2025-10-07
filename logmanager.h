// LogManager: 将 Qt 消息(qDebug/qWarning/qCritical/qFatal)输出到独立日志文件
#ifndef LOGMANAGER_H
#define LOGMANAGER_H

#include <QObject>
#include <QFile>
#include <QMutex>
#include <QDateTime>

class LogManager : public QObject {
    Q_OBJECT
public:
    explicit LogManager(QObject *parent = nullptr);
    ~LogManager();

    // 初始化日志系统；可选自定义日志目录
    void initialize(const QString &customLogDir = QString());

    // 关闭并清理
    void shutdown();

    // 获取当前日志文件完整路径
    QString currentLogFilePath() const;

    // 设置最大单个日志文件大小(字节)。超出后创建新文件(简单递增后缀)
    void setMaxFileSize(qint64 bytes);

    // 设置是否也同步输出到控制台(调试器)
    void setMirrorToConsole(bool enabled);

    // 单例访问
    static LogManager &instance();

private:
    static void messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
    void writeLine(QtMsgType type, const QMessageLogContext &context, const QString &msg);
    QString ensureLogFile();
    QString resolveLogDir(const QString &customLogDir) const;
    QString buildBaseFileName() const; // e.g. ClockWidget_2025-10-07
    QString levelToString(QtMsgType type) const;

private:
    mutable QMutex m_mutex;
    QFile m_file;
    QString m_logDir;
    QString m_baseName;
    qint64 m_maxFileSizeBytes = 5 * 1024 * 1024; // 5MB
    bool m_mirrorToConsole = false;
};

#endif // LOGMANAGER_H


