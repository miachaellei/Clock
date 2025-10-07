#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTimer>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QSystemTrayIcon>
#include <QCloseEvent>
#include <QSettings>
#include <QList>
#include "digitalclock.h"
#include "timezoneconfig.h"
#include "settingsdialog.h"


class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void contextMenuEvent(QContextMenuEvent *event) override;

private slots:
    void updateClocks();
    void showSettings();
    void addTimezone();
    void removeTimezone();
    void toggleAlwaysOnTop();
    void changeOpacity();
    void showAbout();
    void quitApplication();
    void trayIconActivated(QSystemTrayIcon::ActivationReason reason);

private:
    void setupUI();
    void setupMenuBar();
    void setupTrayIcon();
    void setupContextMenu();
    void loadSettings();
    void saveSettings();
    void updateWindowFlags();
    void updateOpacity();
    
    // UI组件
    QWidget *m_centralWidget;
    QVBoxLayout *m_mainLayout;
    QGridLayout *m_clocksLayout;
    QSystemTrayIcon *m_trayIcon;
    QMenu *m_contextMenu;
    SettingsDialog *m_settingsDialog;
    
    // 时钟组件列表
    QList<DigitalClock*> m_clocks;
    QList<TimezoneConfig> m_timezoneConfigs;
    
    // 定时器
    QTimer *m_updateTimer;
    
    // 设置
    QSettings *m_settings;
    bool m_alwaysOnTop;
    int m_opacity;
    bool m_showSeconds;
    bool m_use24HourFormat;
    QPoint m_windowPosition;
    
    // 拖拽相关
    QPoint m_dragPosition;
    bool m_dragging;
};

#endif // MAINWINDOW_H
