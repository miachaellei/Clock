#ifndef SCOPELOGGER_H
#define SCOPELOGGER_H

#include <QElapsedTimer>
#include <QDebug>

class ScopeLogger {
public:
    explicit ScopeLogger(const char *func, const char *file, int line)
        : m_func(func), m_file(file), m_line(line)
    {
        m_timer.start();
        qInfo().nospace() << "→ Enter: " << m_func << " (" << m_file << ':' << m_line << ")";
    }

    ~ScopeLogger()
    {
        qInfo().nospace() << "← Exit : " << m_func << " (elapsed " << m_timer.elapsed() << " ms)";
    }

private:
    const char *m_func;
    const char *m_file;
    int m_line;
    QElapsedTimer m_timer;
};

#define SCOPE_LOG() ScopeLogger _scopeLogger(__FUNCTION__, __FILE__, __LINE__)

#endif // SCOPELOGGER_H


