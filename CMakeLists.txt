cmake_minimum_required(VERSION 3.16)

project(ClockWidget VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 查找Qt6组件
find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

# 启用Qt的MOC、UIC和RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 源文件
set(SOURCES
    main.cpp
    mainwindow.cpp
    digitalclock.cpp
    timezoneconfig.cpp
    settingsdialog.cpp
    logmanager.cpp
)

# 头文件
set(HEADERS
    mainwindow.h
    digitalclock.h
    timezoneconfig.h
    settingsdialog.h
    logmanager.h
)

# UI文件
set(UI_FILES
    mainwindow.ui
    settingsdialog.ui
)

# 资源文件
set(RESOURCES
    resources.qrc
)

# 创建可执行文件
add_executable(ClockWidget
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCES}
)

# 链接Qt库
target_link_libraries(ClockWidget
    Qt6::Core
    Qt6::Widgets
)

# Windows特定设置
if(WIN32)
    set_target_properties(ClockWidget PROPERTIES
        WIN32_EXECUTABLE TRUE
    )
endif()

# 设置输出目录
set_target_properties(ClockWidget PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)
