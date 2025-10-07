#ifndef DIGITALCLOCK_H
#define DIGITALCLOCK_H

#include <QWidget>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTimer>
#include <QTime>
#include <QTimeZone>
#include <QFont>
#include <QColor>
#include <QPainter>
#include <QMouseEvent>
#include "timezoneconfig.h"

class DigitalClock : public QWidget
{
    Q_OBJECT

public:
    explicit DigitalClock(const TimezoneConfig &config, QWidget *parent = nullptr);
    ~DigitalClock();

    void setConfig(const TimezoneConfig &config);
    TimezoneConfig getConfig() const;

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private slots:
    void updateTime();

private:
    void setupUI();
    void updateDisplay();
    void drawDigitalDisplay(QPainter &painter, const QRect &rect, const QString &text);
    void drawSegment(QPainter &painter, const QPoint &pos, int segment, const QColor &color);
    
    TimezoneConfig m_config;
    QTimer *m_timer;
    QTime m_currentTime;
    QFont m_font;
    QColor m_textColor;
    QColor m_backgroundColor;
    QString m_displayText;
    
    // 拖拽相关
    bool m_dragging;
    QPoint m_dragStartPos;
    QPoint m_originalPos;
};

#endif // DIGITALCLOCK_H
