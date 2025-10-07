#include <QApplication>
#include <QStyleFactory>
#include <QDir>
#include <QStandardPaths>
#include "mainwindow.h"
#include "logmanager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // 设置应用程序信息
    app.setApplicationName("桌面时钟挂件");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("ClockWidget");
    app.setOrganizationDomain("clockwidget.com");
    
    // 初始化日志系统（日志目录默认位于用户数据目录的 logs/）
    LogManager::instance().initialize();
    LogManager::instance().setMirrorToConsole(true); // 调试时镜像到控制台，可按需关闭
    
    // 设置应用程序样式
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // 创建主窗口
    MainWindow window;
    window.show();
    
    qInfo() << "应用启动完成" << "日志文件:" << LogManager::instance().currentLogFilePath();
    
    return app.exec();
}
