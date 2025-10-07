#include "timezoneconfig.h"
#include <QDebug>
#include "scopelogger.h"

TimezoneConfig::TimezoneConfig()
    : name("本地时间")
    , timezone(QTimeZone::systemTimeZone())
    , showSeconds(true)
    , use24HourFormat(true)
    , fontSize(20)
    , textColor(Qt::white)
    , backgroundColor(Qt::black)
{
    SCOPE_LOG();
}

TimezoneConfig::TimezoneConfig(const TimezoneConfig &other)
    : name(other.name)
    , timezone(other.timezone)
    , showSeconds(other.showSeconds)
    , use24HourFormat(other.use24HourFormat)
    , fontSize(other.fontSize)
    , textColor(other.textColor)
    , backgroundColor(other.backgroundColor)
{
    SCOPE_LOG();
}

TimezoneConfig& TimezoneConfig::operator=(const TimezoneConfig &other)
{
    SCOPE_LOG();
    if (this != &other) {
        name = other.name;
        timezone = other.timezone;
        showSeconds = other.showSeconds;
        use24HourFormat = other.use24HourFormat;
        fontSize = other.fontSize;
        textColor = other.textColor;
        backgroundColor = other.backgroundColor;
    }
    return *this;
}

bool TimezoneConfig::operator==(const TimezoneConfig &other) const
{
    SCOPE_LOG();
    return name == other.name &&
           timezone == other.timezone &&
           showSeconds == other.showSeconds &&
           use24HourFormat == other.use24HourFormat &&
           fontSize == other.fontSize &&
           textColor == other.textColor &&
           backgroundColor == other.backgroundColor;
}

bool TimezoneConfig::operator!=(const TimezoneConfig &other) const
{
    SCOPE_LOG();
    return !(*this == other);
}

bool TimezoneConfig::isValid() const
{
    SCOPE_LOG();
    return !name.isEmpty() && timezone.isValid();
}

QString TimezoneConfig::getTimezoneId() const
{
    SCOPE_LOG();
    return QString::fromUtf8(timezone.id());
}

void TimezoneConfig::setTimezoneId(const QString &id)
{
    SCOPE_LOG();
    timezone = QTimeZone(id.toUtf8());
}

int TimezoneConfig::getUtcOffset() const
{
    SCOPE_LOG();
    if (!timezone.isValid()) {
        return 0;
    }
    
    QDateTime now = QDateTime::currentDateTime();
    QDateTime utc = now.toUTC();
    QDateTime local = now.toTimeZone(timezone);
    
    int offsetSeconds = utc.secsTo(local);
    return offsetSeconds / 3600; // 转换为小时
}

QString TimezoneConfig::getDisplayName() const
{
    SCOPE_LOG();
    if (!timezone.isValid()) {
        return name;
    }
    
    int offset = getUtcOffset();
    QString offsetStr;
    
    if (offset >= 0) {
        offsetStr = QString("+%1").arg(offset);
    } else {
        offsetStr = QString("%1").arg(offset);
    }
    
    return QString("%1 (UTC%2)").arg(name).arg(offsetStr);
}
