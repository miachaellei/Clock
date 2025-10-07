#!/bin/bash

echo "正在编译桌面时钟挂件程序..."
echo

# 检查qmake命令
if ! command -v qmake &> /dev/null; then
    echo "错误: 未找到qmake命令，请确保Qt已正确安装并添加到PATH环境变量中"
    echo "请安装Qt 6.0或更高版本"
    exit 1
fi

# 创建构建目录
mkdir -p build
cd build

# 生成Makefile
echo "正在生成Makefile..."
qmake ../ClockWidget.pro
if [ $? -ne 0 ]; then
    echo "错误: qmake执行失败"
    exit 1
fi

# 编译项目
echo "正在编译项目..."
make -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
if [ $? -ne 0 ]; then
    echo "错误: 编译失败"
    exit 1
fi

echo
echo "编译完成！"
echo "可执行文件位置: build/bin/ClockWidget"
echo
