#include "mainwindow.h"
#include <QApplication>
#include <QScreen>
#include <QMessageBox>
#include <QInputDialog>
#include <QSlider>
#include <QSpinBox>
#include <QLabel>
#include <QPushButton>
#include <QGroupBox>
#include <QComboBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QMouseEvent>
#include <QContextMenuEvent>
#include <QDebug>
#include "scopelogger.h"
#include <QPoint>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_centralWidget(nullptr)
    , m_mainLayout(nullptr)
    , m_clocksLayout(nullptr)
    , m_trayIcon(nullptr)
    , m_contextMenu(nullptr)
    , m_settingsDialog(nullptr)
    , m_updateTimer(nullptr)
    , m_settings(nullptr)
    , m_alwaysOnTop(false)
    , m_opacity(100)
    , m_showSeconds(true)
    , m_use24HourFormat(true)
    , m_windowPosition(QPoint(200,200))
    , m_dragging(false)
{
    SCOPE_LOG();
    // 初始化设置
    m_settings = new QSettings("ClockWidget", "DesktopClock", this);
    
    // 设置窗口属性
    setWindowFlags(Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint | Qt::Tool);
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_NoSystemBackground);
    
    // 初始化UI
    setupUI();
    setupMenuBar();
    setupTrayIcon();
    setupContextMenu();
    
    // 加载设置
    loadSettings();

    // 设置窗口大小和位置
    resize(400, 200);
    move(m_windowPosition);

    
    // 设置定时器
    m_updateTimer = new QTimer(this);
    connect(m_updateTimer, &QTimer::timeout, this, &MainWindow::updateClocks);
    m_updateTimer->start(1000); // 每秒更新一次
    
    // 添加默认时区
    if (m_timezoneConfigs.isEmpty()) {
        TimezoneConfig localConfig;
        localConfig.name = "本地时间";
        localConfig.timezone = QTimeZone::systemTimeZone();
        localConfig.showSeconds = true;
        localConfig.use24HourFormat = true;
        localConfig.fontSize = 24;
        localConfig.textColor = QColor(255, 255, 255);
        localConfig.backgroundColor = QColor(0, 0, 0, 100);
        m_timezoneConfigs.append(localConfig);
        
        // 添加纽约时间
        TimezoneConfig nyConfig;
        nyConfig.name = "纽约时间";
        nyConfig.timezone = QTimeZone("America/New_York");
        nyConfig.showSeconds = true;
        nyConfig.use24HourFormat = false;
        nyConfig.fontSize = 20;
        nyConfig.textColor = QColor(0, 255, 0);
        nyConfig.backgroundColor = QColor(0, 0, 0, 80);
        m_timezoneConfigs.append(nyConfig);
        
        // 添加伦敦时间
        TimezoneConfig londonConfig;
        londonConfig.name = "伦敦时间";
        londonConfig.timezone = QTimeZone("Europe/London");
        londonConfig.showSeconds = true;
        londonConfig.use24HourFormat = true;
        londonConfig.fontSize = 20;
        londonConfig.textColor = QColor(255, 255, 0);
        londonConfig.backgroundColor = QColor(0, 0, 0, 80);
        m_timezoneConfigs.append(londonConfig);
    }
    
    // 创建时钟组件
    updateClocks();
}

MainWindow::~MainWindow()
{
    SCOPE_LOG();
    saveSettings();
}

void MainWindow::setupUI()
{
    SCOPE_LOG();
    m_centralWidget = new QWidget(this);
    setCentralWidget(m_centralWidget);
    
    m_mainLayout = new QVBoxLayout(m_centralWidget);
    m_mainLayout->setContentsMargins(10, 10, 10, 10);
    m_mainLayout->setSpacing(5);
    
    m_clocksLayout = new QGridLayout();
    m_clocksLayout->setSpacing(10);
    m_mainLayout->addLayout(m_clocksLayout);
    
    // 设置样式
    m_centralWidget->setStyleSheet(
        "QWidget {"
        "    background-color: rgba(0, 0, 0, 100);"
        "    border-radius: 10px;"
        "    border: 1px solid rgba(255, 255, 255, 50);"
        "}"
    );
}

void MainWindow::setupMenuBar()
{
    SCOPE_LOG();
    QMenuBar *menuBar = this->menuBar();
    menuBar->setVisible(false); // 隐藏菜单栏，使用右键菜单
}

void MainWindow::setupTrayIcon()
{
    SCOPE_LOG();
    m_trayIcon = new QSystemTrayIcon(this);
    m_trayIcon->setIcon(QIcon(":/icons/clock.png"));
    m_trayIcon->setToolTip("桌面时钟挂件");
    
    QMenu *trayMenu = new QMenu(this);
    trayMenu->addAction("设置", this, &MainWindow::showSettings);
    trayMenu->addAction("添加时区", this, &MainWindow::addTimezone);
    trayMenu->addSeparator();
    trayMenu->addAction("置顶显示", this, &MainWindow::toggleAlwaysOnTop)->setCheckable(true);
    trayMenu->addAction("透明度", this, &MainWindow::changeOpacity);
    trayMenu->addSeparator();
    trayMenu->addAction("关于", this, &MainWindow::showAbout);
    trayMenu->addAction("退出", this, &MainWindow::quitApplication);
    
    m_trayIcon->setContextMenu(trayMenu);
    m_trayIcon->show();
    
    connect(m_trayIcon, &QSystemTrayIcon::activated, this, &MainWindow::trayIconActivated);
}

void MainWindow::setupContextMenu()
{
    SCOPE_LOG();
    m_contextMenu = new QMenu(this);
    m_contextMenu->addAction("设置", this, &MainWindow::showSettings);
    m_contextMenu->addAction("添加时区", this, &MainWindow::addTimezone);
    m_contextMenu->addSeparator();
    m_contextMenu->addAction("置顶显示", this, &MainWindow::toggleAlwaysOnTop)->setCheckable(true);
    m_contextMenu->addAction("透明度", this, &MainWindow::changeOpacity);
    m_contextMenu->addSeparator();
    m_contextMenu->addAction("关于", this, &MainWindow::showAbout);
    m_contextMenu->addAction("退出", this, &MainWindow::quitApplication);
}

void MainWindow::updateClocks()
{
    SCOPE_LOG();
    // 清除现有时钟
    for (DigitalClock *clock : m_clocks) {
        m_clocksLayout->removeWidget(clock);
        clock->deleteLater();
    }
    m_clocks.clear();
    
    // 重新创建时钟
    int row = 0, col = 0;
    int maxCols = 2; // 每行最多2个时钟
    
    for (const TimezoneConfig &config : m_timezoneConfigs) {
        DigitalClock *clock = new DigitalClock(config, this);
        m_clocks.append(clock);
        m_clocksLayout->addWidget(clock, row, col);
        
        col++;
        if (col >= maxCols) {
            col = 0;
            row++;
        }
    }
    
    // 调整窗口大小
    adjustSize();
}

void MainWindow::showSettings()
{
    SCOPE_LOG();
    if (!m_settingsDialog) {
        m_settingsDialog = new SettingsDialog(this);
        connect(m_settingsDialog, &SettingsDialog::settingsChanged, this, [this]() {
            // 从对话框获取最新配置并保存
            m_timezoneConfigs = m_settingsDialog->getTimezoneConfigs();
            m_opacity = m_settingsDialog->getOpacity();
            m_alwaysOnTop = m_settingsDialog->getAlwaysOnTop();
            saveSettings();
            updateWindowFlags();
            updateOpacity();
            updateClocks();
        });
    }
    m_settingsDialog->setTimezoneConfigs(m_timezoneConfigs);
    m_settingsDialog->setOpacity(m_opacity);
    m_settingsDialog->setAlwaysOnTop(m_alwaysOnTop);
    m_settingsDialog->show();
}

void MainWindow::addTimezone()
{
    SCOPE_LOG();
    bool ok;
    QString name = QInputDialog::getText(this, "添加时区", "时区名称:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;
    
    // 这里可以添加时区选择对话框
    // 暂时添加一个默认时区
    TimezoneConfig newConfig;
    newConfig.name = name;
    newConfig.timezone = QTimeZone::systemTimeZone();
    newConfig.showSeconds = true;
    newConfig.use24HourFormat = true;
    newConfig.fontSize = 20;
    newConfig.textColor = QColor(255, 255, 255);
    newConfig.backgroundColor = QColor(0, 0, 0, 80);
    
    m_timezoneConfigs.append(newConfig);
    updateClocks();
    saveSettings();
}

void MainWindow::removeTimezone()
{
    SCOPE_LOG();
    if (m_timezoneConfigs.size() <= 1) {
        QMessageBox::information(this, "提示", "至少需要保留一个时区！");
        return;
    }
    
    QStringList timezoneNames;
    for (const TimezoneConfig &config : m_timezoneConfigs) {
        timezoneNames << config.name;
    }
    
    bool ok;
    QString selected = QInputDialog::getItem(this, "删除时区", "选择要删除的时区:", timezoneNames, 0, false, &ok);
    if (!ok) return;
    
    for (int i = 0; i < m_timezoneConfigs.size(); ++i) {
        if (m_timezoneConfigs[i].name == selected) {
            m_timezoneConfigs.removeAt(i);
            break;
        }
    }
    
    updateClocks();
    saveSettings();
}

void MainWindow::toggleAlwaysOnTop()
{
    SCOPE_LOG();
    m_alwaysOnTop = !m_alwaysOnTop;
    updateWindowFlags();
    saveSettings();
}

void MainWindow::changeOpacity()
{
    SCOPE_LOG();
    bool ok;
    int opacity = QInputDialog::getInt(this, "设置透明度", "透明度 (0-100):", m_opacity, 0, 100, 1, &ok);
    if (ok) {
        m_opacity = opacity;
        updateOpacity();
        saveSettings();
    }
}

void MainWindow::showAbout()
{
    SCOPE_LOG();
    QMessageBox::about(this, "关于", 
        "桌面时钟挂件 v1.0.0\n\n"
        "一个支持多时区显示的桌面时钟挂件程序。\n"
        "支持自定义透明度、置顶显示等功能。\n\n"
        "使用Qt框架开发。");
}

void MainWindow::quitApplication()
{
    SCOPE_LOG();
    QApplication::quit();
}

void MainWindow::trayIconActivated(QSystemTrayIcon::ActivationReason reason)
{
    SCOPE_LOG();
    if (reason == QSystemTrayIcon::DoubleClick) {
        if (isVisible()) {
            hide();
        } else {
            show();
        }
    }
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    SCOPE_LOG();
    if (m_trayIcon->isVisible()) {
        hide();
        event->ignore();
    } else {
        event->accept();
    }
    m_windowPosition = this->pos();
    m_settings->setValue("windowPos",m_windowPosition);

}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    SCOPE_LOG();
    if (event->button() == Qt::LeftButton) {
        m_dragging = true;
        m_dragPosition = event->globalPosition().toPoint() - frameGeometry().topLeft();
        event->accept();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    SCOPE_LOG();
    if (event->buttons() & Qt::LeftButton && m_dragging) {
        move(event->globalPosition().toPoint() - m_dragPosition);
        event->accept();
    }
}

void MainWindow::contextMenuEvent(QContextMenuEvent *event)
{
    SCOPE_LOG();
    m_contextMenu->exec(event->globalPos());
}

void MainWindow::loadSettings()
{
    SCOPE_LOG();
    m_alwaysOnTop = m_settings->value("alwaysOnTop", false).toBool();
    m_opacity = m_settings->value("opacity", 100).toInt();
    m_showSeconds = m_settings->value("showSeconds", true).toBool();
    m_use24HourFormat = m_settings->value("use24HourFormat", true).toBool();
    m_windowPosition = m_settings->value("windowPos",QPoint(200,200)).toPoint();
    
    // 加载时区配置
    int timezoneCount = m_settings->value("timezoneCount", 0).toInt();
    m_timezoneConfigs.clear();
    
    for (int i = 0; i < timezoneCount; ++i) {
        TimezoneConfig config;
        QString prefix = QString("timezone_%1_").arg(i);
        config.name = m_settings->value(prefix + "name").toString();
        config.timezone = QTimeZone(m_settings->value(prefix + "timezone").toByteArray());
        config.showSeconds = m_settings->value(prefix + "showSeconds", true).toBool();
        config.use24HourFormat = m_settings->value(prefix + "use24HourFormat", true).toBool();
        config.fontSize = m_settings->value(prefix + "fontSize", 20).toInt();
        config.textColor = m_settings->value(prefix + "textColor").value<QColor>();
        config.backgroundColor = m_settings->value(prefix + "backgroundColor").value<QColor>();
        m_timezoneConfigs.append(config);
    }
    
    updateWindowFlags();
    updateOpacity();
}

void MainWindow::saveSettings()
{
    SCOPE_LOG();
    m_settings->setValue("alwaysOnTop", m_alwaysOnTop);
    m_settings->setValue("opacity", m_opacity);
    m_settings->setValue("showSeconds", m_showSeconds);
    m_settings->setValue("use24HourFormat", m_use24HourFormat);
    m_settings->setValue("windowPos",m_windowPosition);
    // 保存时区配置
    m_settings->setValue("timezoneCount", m_timezoneConfigs.size());
    for (int i = 0; i < m_timezoneConfigs.size(); ++i) {
        const TimezoneConfig &config = m_timezoneConfigs[i];
        QString prefix = QString("timezone_%1_").arg(i);
        m_settings->setValue(prefix + "name", config.name);
        m_settings->setValue(prefix + "timezone", config.timezone.id());
        m_settings->setValue(prefix + "showSeconds", config.showSeconds);
        m_settings->setValue(prefix + "use24HourFormat", config.use24HourFormat);
        m_settings->setValue(prefix + "fontSize", config.fontSize);
        m_settings->setValue(prefix + "textColor", config.textColor);
        m_settings->setValue(prefix + "backgroundColor", config.backgroundColor);
    }
    
    m_settings->sync();
}

void MainWindow::updateWindowFlags()
{
    SCOPE_LOG();
    Qt::WindowFlags flags = Qt::FramelessWindowHint | Qt::Tool;
    if (m_alwaysOnTop) {
        flags |= Qt::WindowStaysOnTopHint;
    }
    setWindowFlags(flags);
    show();
}

void MainWindow::updateOpacity()
{
    SCOPE_LOG();
    setWindowOpacity(m_opacity / 100.0);
}
