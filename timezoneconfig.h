#ifndef TIMEZONECONFIG_H
#define TIMEZONECONFIG_H

#include <QString>
#include <QTimeZone>
#include <QColor>
#include <QFont>

class TimezoneConfig
{
public:
    TimezoneConfig();
    TimezoneConfig(const TimezoneConfig &other);
    TimezoneConfig& operator=(const TimezoneConfig &other);
    
    // 时区信息
    QString name;                    // 时区显示名称
    QTimeZone timezone;              // Qt时区对象
    
    // 显示设置
    bool showSeconds;                // 是否显示秒
    bool use24HourFormat;           // 是否使用24小时制
    
    // 外观设置
    int fontSize;                    // 字体大小
    QColor textColor;               // 文字颜色
    QColor backgroundColor;         // 背景颜色
    
    // 比较操作符
    bool operator==(const TimezoneConfig &other) const;
    bool operator!=(const TimezoneConfig &other) const;
    
    // 验证配置是否有效
    bool isValid() const;
    
    // 获取时区ID字符串
    QString getTimezoneId() const;
    void setTimezoneId(const QString &id);
    
    // 获取时区偏移量（小时）
    int getUtcOffset() const;
    
    // 获取时区显示名称（包含偏移量）
    QString getDisplayName() const;
};

#endif // TIMEZONECONFIG_H
