QT += core widgets

CONFIG += c++17

TARGET = ClockWidget
TEMPLATE = app

# 定义源文件
SOURCES += \
    main.cpp \
    mainwindow.cpp \
    digitalclock.cpp \
    timezoneconfig.cpp \
    settingsdialog.cpp \
    logmanager.cpp

# 定义头文件
HEADERS += \
    mainwindow.h \
    digitalclock.h \
    timezoneconfig.h \
    settingsdialog.h \
    logmanager.h

# 定义UI文件
FORMS += \
    mainwindow.ui \
    settingsdialog.ui

# 定义资源文件
RESOURCES += \
    resources.qrc

# Windows特定设置
win32 {
    RC_ICONS = icon.ico
    QMAKE_TARGET_PRODUCT = "桌面时钟挂件"
    QMAKE_TARGET_DESCRIPTION = "多时区桌面时钟挂件"
    QMAKE_TARGET_COPYRIGHT = "Copyright 2024"
    QMAKE_TARGET_VERSION = "1.0.0"
}

# 编译设置
CONFIG += debug_and_release
CONFIG(debug, debug|release) {
    TARGET = $$join(TARGET,,,d)
}

# 输出目录
DESTDIR = bin
OBJECTS_DIR = build/obj
MOC_DIR = build/moc
RCC_DIR = build/rcc
UI_DIR = build/ui
