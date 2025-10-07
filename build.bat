@echo off
echo 正在编译桌面时钟挂件程序...
echo.

REM 检查Qt环境
where qmake >nul 2>&1
if %errorlevel% neq 0 (
    echo 错误: 未找到qmake命令，请确保Qt已正确安装并添加到PATH环境变量中
    echo 请安装Qt 6.0或更高版本
    pause
    exit /b 1
)

REM 创建构建目录
if not exist "build" mkdir build
cd build

REM 生成Makefile
echo 正在生成Makefile...
qmake ..\ClockWidget.pro
if %errorlevel% neq 0 (
    echo 错误: qmake执行失败
    pause
    exit /b 1
)

REM 编译项目
echo 正在编译项目...
nmake
if %errorlevel% neq 0 (
    echo 错误: 编译失败
    pause
    exit /b 1
)

echo.
echo 编译完成！
echo 可执行文件位置: build\bin\ClockWidget.exe
echo.
echo 按任意键退出...
pause >nul
