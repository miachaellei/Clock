#include "digitalclock.h"
#include <QApplication>
#include <QScreen>
#include <QDebug>
#include "scopelogger.h"
#include <QPainterPath>
#include <QLinearGradient>

DigitalClock::DigitalClock(const TimezoneConfig &config, QWidget *parent)
    : QWidget(parent)
    , m_config(config)
    , m_timer(nullptr)
    , m_textColor(Qt::white)
    , m_backgroundColor(Qt::black)
    , m_dragging(false)
{
    SCOPE_LOG();
    setupUI();
    
    // 设置定时器
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &DigitalClock::updateTime);
    m_timer->start(1000); // 每秒更新一次
    
    // 立即更新一次
    updateTime();
}

DigitalClock::~DigitalClock()
{
    SCOPE_LOG();
}

void DigitalClock::setConfig(const TimezoneConfig &config)
{
    SCOPE_LOG();
    m_config = config;
    // 同步外观与样式
    m_font.setPointSize(m_config.fontSize);
    m_textColor = m_config.textColor;
    m_backgroundColor = m_config.backgroundColor;
    setStyleSheet(QString(
        "background-color: rgba(%1, %2, %3, %4);"
        "border: 2px solid rgba(255, 255, 255, 100);"
        "border-radius: 10px;"
    ).arg(m_backgroundColor.red())
     .arg(m_backgroundColor.green())
     .arg(m_backgroundColor.blue())
     .arg(m_backgroundColor.alpha()));
    updateDisplay();
}

TimezoneConfig DigitalClock::getConfig() const
{
    SCOPE_LOG();
    return m_config;
}

void DigitalClock::setupUI()
{
    SCOPE_LOG();
    setMinimumSize(200, 80);
    setMaximumSize(400, 120);
    
    // 设置字体
    m_font.setFamily("Consolas");
    m_font.setPointSize(m_config.fontSize);
    m_font.setBold(true);
    
    // 设置颜色
    m_textColor = m_config.textColor;
    m_backgroundColor = m_config.backgroundColor;
    
    // 设置样式（仅作用于当前实例）
    setStyleSheet(QString(
        "background-color: rgba(%1, %2, %3, %4);"
        "border: 2px solid rgba(255, 255, 255, 100);"
        "border-radius: 10px;"
    ).arg(m_backgroundColor.red())
     .arg(m_backgroundColor.green())
     .arg(m_backgroundColor.blue())
     .arg(m_backgroundColor.alpha()));
}

void DigitalClock::updateTime()
{
    SCOPE_LOG();
    QDateTime now = QDateTime::currentDateTime();
    QDateTime localTime = now.toTimeZone(m_config.timezone);
    m_currentTime = localTime.time();
    
    updateDisplay();
}

void DigitalClock::updateDisplay()
{
    SCOPE_LOG();
    QString timeFormat;
    if (m_config.use24HourFormat) {
        timeFormat = m_config.showSeconds ? "hh:mm:ss" : "hh:mm";
    } else {
        timeFormat = m_config.showSeconds ? "h:mm:ss AP" : "h:mm AP";
    }
    
    m_displayText = m_currentTime.toString(timeFormat);
    
    // 更新窗口标题（用于调试）
    setToolTip(QString("%1\n%2").arg(m_config.name).arg(m_displayText));
    
    update(); // 触发重绘
}

void DigitalClock::paintEvent(QPaintEvent *event)
{
    SCOPE_LOG();
    Q_UNUSED(event)
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制背景
    QRect rect = this->rect();
    painter.fillRect(rect, m_backgroundColor);
    
    // 绘制边框
    painter.setPen(QPen(QColor(255, 255, 255, 100), 2));
    painter.drawRoundedRect(rect.adjusted(1, 1, -1, -1), 10, 10);
    
    // 绘制时区名称
    painter.setPen(QColor(255, 255, 255, 200));
    QFont nameFont = m_font;
    nameFont.setPointSize(m_config.fontSize / 2);
    painter.setFont(nameFont);
    
    QRect nameRect = QRect(10, 5, rect.width() - 20, 20);
    painter.drawText(nameRect, Qt::AlignCenter, m_config.name);
    
    // 绘制时间
    painter.setPen(m_textColor);
    painter.setFont(m_font);
    
    QRect timeRect = QRect(10, 25, rect.width() - 20, rect.height() - 30);
    painter.drawText(timeRect, Qt::AlignCenter, m_displayText);
}

void DigitalClock::drawDigitalDisplay(QPainter &painter, const QRect &rect, const QString &text)
{
    SCOPE_LOG();
    // 这里可以实现更复杂的数码管显示效果
    // 目前使用简单的文本绘制
    painter.drawText(rect, Qt::AlignCenter, text);
}

void DigitalClock::drawSegment(QPainter &painter, const QPoint &pos, int segment, const QColor &color)
{
    SCOPE_LOG();
    // 数码管段绘制（7段显示器）
    // 这里可以实现真正的数码管效果
    Q_UNUSED(painter)
    Q_UNUSED(pos)
    Q_UNUSED(segment)
    Q_UNUSED(color)
}

void DigitalClock::mousePressEvent(QMouseEvent *event)
{
    SCOPE_LOG();
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragStartPos = event->globalPosition().toPoint();
        m_originalPos = this->pos();
        event->accept();
    }
}

void DigitalClock::mouseMoveEvent(QMouseEvent *event)
{
    SCOPE_LOG();
    if (m_dragging && (event->buttons() & Qt::LeftButton)) {
        QPoint delta = event->globalPosition().toPoint() - m_dragStartPos;
        move(m_originalPos + delta);
        event->accept();
    }
}

void DigitalClock::mouseReleaseEvent(QMouseEvent *event)
{
    SCOPE_LOG();
    if (event->button() == Qt::LeftButton) {
        m_dragging = false;
        event->accept();
    }
}
