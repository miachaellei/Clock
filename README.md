# 桌面时钟挂件

一个基于Qt的Windows桌面时钟挂件程序，支持多时区显示、自定义透明度和置顶显示等功能。

## 功能特性

- 🕐 **多时区支持** - 同时显示多个时区的时钟
- 🎨 **自定义外观** - 可设置字体大小、颜色、背景色等
- 🔧 **透明度调节** - 支持窗口透明度设置
- 📌 **置顶显示** - 可设置窗口始终置顶
- ⚙️ **灵活配置** - 支持12/24小时制、显示/隐藏秒数
- 🖱️ **拖拽移动** - 支持拖拽移动时钟位置
- 🔔 **系统托盘** - 最小化到系统托盘

## 支持的时区

- 亚洲：上海、东京、首尔
- 美洲：纽约、洛杉矶、芝加哥
- 欧洲：伦敦、巴黎、柏林
- 大洋洲：悉尼、墨尔本、奥克兰
- 太平洋：夏威夷

## 编译要求

- Qt 6.0 或更高版本（推荐）
- Qt 5.15+ 也支持（但建议使用Qt6）
- C++17 编译器
- CMake 3.16 或更高版本（如果使用CMake构建）

## Qt6兼容性

本项目已针对Qt6进行了优化，主要改进包括：
- 使用QScreen替代已弃用的QDesktopWidget
- 使用现代Qt6 API
- 确保与Qt6的完全兼容性

## 编译方法

### 使用qmake（推荐）

```bash
# 生成Makefile
qmake ClockWidget.pro

# 编译
make

# 在Windows上使用nmake
nmake
```

### 使用CMake

```bash
# 创建构建目录
mkdir build
cd build

# 配置项目
cmake ..

# 编译
cmake --build .
```

## 使用方法

1. 运行程序后，时钟会显示在桌面上
2. 右键点击时钟可以打开设置菜单
3. 在设置中可以：
   - 添加/删除时区
   - 调整透明度
   - 设置置顶显示
   - 自定义时钟外观
4. 左键拖拽可以移动时钟位置
5. 双击系统托盘图标可以显示/隐藏时钟

## 快捷键

- 右键：打开上下文菜单
- 左键拖拽：移动时钟位置

## 配置文件

程序设置会保存在以下位置：
- Windows: `%APPDATA%/ClockWidget/DesktopClock.ini`

## 技术实现

- **框架**: Qt 6
- **语言**: C++17
- **UI**: Qt Widgets
- **时区**: QTimeZone
- **配置**: QSettings
- **样式**: CSS样式表

## 项目结构

```
ClockWidget/
├── main.cpp                 # 程序入口
├── mainwindow.h/cpp         # 主窗口类
├── digitalclock.h/cpp       # 数码时钟组件
├── timezoneconfig.h/cpp     # 时区配置类
├── settingsdialog.h/cpp     # 设置对话框
├── mainwindow.ui            # 主窗口UI文件
├── settingsdialog.ui        # 设置对话框UI文件
├── resources.qrc            # 资源文件
├── style.css                # 样式表
├── ClockWidget.pro          # qmake项目文件
├── CMakeLists.txt           # CMake项目文件
└── README.md                # 说明文档
```

## 开发说明

### 添加新时区

1. 在 `settingsdialog.cpp` 的 `setupTimezoneTab()` 函数中添加时区ID
2. 时区ID格式：`"Continent/City"`（如：`"Asia/Shanghai"`）

### 自定义样式

修改 `style.css` 文件可以自定义程序外观。

### 扩展功能

- 可以添加更多时区
- 可以实现更复杂的数码管显示效果
- 可以添加闹钟功能
- 可以添加天气信息显示

## 许可证

本项目采用MIT许可证。

## 贡献

欢迎提交Issue和Pull Request来改进这个项目。

## 更新日志

### v1.0.1
- 修复Qt6兼容性问题
- 将QDesktopWidget替换为QScreen
- 确保与Qt6的完全兼容性

### v1.0.0
- 初始版本发布
- 支持多时区显示
- 支持透明度调节
- 支持置顶显示
- 支持自定义外观
