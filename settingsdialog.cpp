#include "settingsdialog.h"
#include <QApplication>
#include <QMessageBox>
#include <QDebug>
#include "scopelogger.h"
#include <QTimeZone>
#include <QDateTime>
#include <QFont>
#include <QPainter>
#include <QPixmap>

SettingsDialog::SettingsDialog(QWidget *parent)
    : QDialog(parent)
    , m_tabWidget(nullptr)
    , m_generalTab(nullptr)
    , m_timezoneTab(nullptr)
    , m_timezoneList(nullptr)
    , m_addButton(nullptr)
    , m_removeButton(nullptr)
    , m_upButton(nullptr)
    , m_downButton(nullptr)
    , m_timezoneGroup(nullptr)
    , m_nameEdit(nullptr)
    , m_timezoneCombo(nullptr)
    , m_showSecondsCheckBox(nullptr)
    , m_use24HourFormatCheckBox(nullptr)
    , m_fontSizeSpinBox(nullptr)
    , m_textColorButton(nullptr)
    , m_backgroundColorButton(nullptr)
    , m_previewLabel(nullptr)
    , m_applyButton(nullptr)
    , m_okButton(nullptr)
    , m_cancelButton(nullptr)
    , m_currentTimezoneIndex(-1)
    , m_opacity(100)
    , m_alwaysOnTop(false)
    , m_colorDialog(nullptr)
    , m_currentTextColor(Qt::white)
    , m_currentBackgroundColor(Qt::black)
{
    SCOPE_LOG();
    setupUI();
    setWindowTitle("设置");
    setModal(true);
    resize(600, 500);
}

SettingsDialog::~SettingsDialog()
{
    SCOPE_LOG();
}

void SettingsDialog::setTimezoneConfigs(const QList<TimezoneConfig> &configs)
{
    SCOPE_LOG();
    m_timezoneConfigs = configs;
    updateTimezoneList();
}

QList<TimezoneConfig> SettingsDialog::getTimezoneConfigs() const
{
    SCOPE_LOG();
    return m_timezoneConfigs;
}

void SettingsDialog::setOpacity(int opacity)
{
    SCOPE_LOG();
    m_opacity = opacity;
    m_opacitySlider->setValue(opacity);
    m_opacityLabel->setText(QString("透明度: %1%").arg(opacity));
}

int SettingsDialog::getOpacity() const
{
    SCOPE_LOG();
    return m_opacity;
}

void SettingsDialog::setAlwaysOnTop(bool alwaysOnTop)
{
    SCOPE_LOG();
    m_alwaysOnTop = alwaysOnTop;
    m_alwaysOnTopCheckBox->setChecked(alwaysOnTop);
}

bool SettingsDialog::getAlwaysOnTop() const
{
    SCOPE_LOG();
    return m_alwaysOnTop;
}

void SettingsDialog::setupUI()
{
    SCOPE_LOG();
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    
    // 创建标签页
    m_tabWidget = new QTabWidget(this);
    mainLayout->addWidget(m_tabWidget);
    
    setupGeneralTab();
    setupTimezoneTab();
    
    // 创建按钮
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    m_applyButton = new QPushButton("应用", this);
    m_okButton = new QPushButton("确定", this);
    m_cancelButton = new QPushButton("取消", this);
    
    buttonLayout->addStretch();
    buttonLayout->addWidget(m_applyButton);
    buttonLayout->addWidget(m_okButton);
    buttonLayout->addWidget(m_cancelButton);
    
    mainLayout->addLayout(buttonLayout);
    
    // 连接信号
    connect(m_applyButton, &QPushButton::clicked, this, &SettingsDialog::onApply);
    connect(m_okButton, &QPushButton::clicked, this, &SettingsDialog::onOK);
    connect(m_cancelButton, &QPushButton::clicked, this, &SettingsDialog::onCancel);
}

void SettingsDialog::setupGeneralTab()
{
    SCOPE_LOG();
    m_generalTab = new QWidget();
    m_tabWidget->addTab(m_generalTab, "常规设置");
    
    QVBoxLayout *layout = new QVBoxLayout(m_generalTab);
    
    // 透明度设置
    QGroupBox *opacityGroup = new QGroupBox("透明度设置", this);
    QVBoxLayout *opacityLayout = new QVBoxLayout(opacityGroup);
    
    m_opacitySlider = new QSlider(Qt::Horizontal, this);
    m_opacitySlider->setRange(10, 100);
    m_opacitySlider->setValue(100);
    
    m_opacityLabel = new QLabel("透明度: 100%", this);
    
    opacityLayout->addWidget(m_opacityLabel);
    opacityLayout->addWidget(m_opacitySlider);
    
    connect(m_opacitySlider, &QSlider::valueChanged, this, [this](int value) {
        m_opacity = value;
        m_opacityLabel->setText(QString("透明度: %1%").arg(value));
    });
    
    // 窗口设置
    QGroupBox *windowGroup = new QGroupBox("窗口设置", this);
    QVBoxLayout *windowLayout = new QVBoxLayout(windowGroup);
    
    m_alwaysOnTopCheckBox = new QCheckBox("始终置顶显示", this);
    windowLayout->addWidget(m_alwaysOnTopCheckBox);
    
    connect(m_alwaysOnTopCheckBox, &QCheckBox::toggled, this, [this](bool checked) {
        m_alwaysOnTop = checked;
    });
    
    layout->addWidget(opacityGroup);
    layout->addWidget(windowGroup);
    layout->addStretch();
}

void SettingsDialog::setupTimezoneTab()
{
    SCOPE_LOG();
    m_timezoneTab = new QWidget();
    m_tabWidget->addTab(m_timezoneTab, "时区设置");
    
    QHBoxLayout *mainLayout = new QHBoxLayout(m_timezoneTab);
    
    // 左侧：时区列表
    QVBoxLayout *leftLayout = new QVBoxLayout();
    
    QLabel *listLabel = new QLabel("时区列表:", this);
    leftLayout->addWidget(listLabel);
    
    m_timezoneList = new QListWidget(this);
    leftLayout->addWidget(m_timezoneList);
    
    // 时区列表按钮
    QHBoxLayout *listButtonLayout = new QHBoxLayout();
    m_addButton = new QPushButton("添加", this);
    m_removeButton = new QPushButton("删除", this);
    m_upButton = new QPushButton("上移", this);
    m_downButton = new QPushButton("下移", this);
    
    listButtonLayout->addWidget(m_addButton);
    listButtonLayout->addWidget(m_removeButton);
    listButtonLayout->addWidget(m_upButton);
    listButtonLayout->addWidget(m_downButton);
    
    leftLayout->addLayout(listButtonLayout);
    
    // 右侧：时区编辑表单
    m_timezoneGroup = new QGroupBox("时区设置", this);
    QVBoxLayout *formLayout = new QVBoxLayout(m_timezoneGroup);
    
    // 时区名称
    QHBoxLayout *nameLayout = new QHBoxLayout();
    nameLayout->addWidget(new QLabel("名称:", this));
    m_nameEdit = new QLineEdit(this);
    nameLayout->addWidget(m_nameEdit);
    formLayout->addLayout(nameLayout);
    
    // 时区选择
    QHBoxLayout *timezoneLayout = new QHBoxLayout();
    timezoneLayout->addWidget(new QLabel("时区:", this));
    m_timezoneCombo = new QComboBox(this);
    timezoneLayout->addWidget(m_timezoneCombo);
    formLayout->addLayout(timezoneLayout);
    
    // 填充时区选项
    QStringList timezones = {
        "Asia/Shanghai", "Asia/Tokyo", "Asia/Seoul",
        "America/New_York", "America/Los_Angeles", "America/Chicago",
        "Europe/London", "Europe/Paris", "Europe/Berlin",
        "Australia/Sydney", "Australia/Melbourne",
        "Pacific/Auckland", "Pacific/Honolulu"
    };
    
    for (const QString &tz : timezones) {
        QTimeZone tzObj(tz.toUtf8());
        if (tzObj.isValid()) {
            QString displayName = QString("%1 (%2)").arg(tz).arg(tzObj.displayName(QTimeZone::StandardTime));
            m_timezoneCombo->addItem(displayName, tz);
        }
    }
    
    // 显示选项
    m_showSecondsCheckBox = new QCheckBox("显示秒", this);
    m_use24HourFormatCheckBox = new QCheckBox("24小时制", this);
    formLayout->addWidget(m_showSecondsCheckBox);
    formLayout->addWidget(m_use24HourFormatCheckBox);
    
    // 字体大小
    QHBoxLayout *fontSizeLayout = new QHBoxLayout();
    fontSizeLayout->addWidget(new QLabel("字体大小:", this));
    m_fontSizeSpinBox = new QSpinBox(this);
    m_fontSizeSpinBox->setRange(8, 48);
    m_fontSizeSpinBox->setValue(20);
    fontSizeLayout->addWidget(m_fontSizeSpinBox);
    formLayout->addLayout(fontSizeLayout);
    
    // 颜色设置
    QHBoxLayout *colorLayout = new QHBoxLayout();
    m_textColorButton = new QPushButton("文字颜色", this);
    m_backgroundColorButton = new QPushButton("背景颜色", this);
    colorLayout->addWidget(m_textColorButton);
    colorLayout->addWidget(m_backgroundColorButton);
    formLayout->addLayout(colorLayout);
    
    // 预览
    m_previewLabel = new QLabel("预览", this);
    m_previewLabel->setAlignment(Qt::AlignCenter);
    m_previewLabel->setMinimumHeight(60);
    m_previewLabel->setStyleSheet("border: 1px solid gray; background-color: black; color: white;");
    formLayout->addWidget(m_previewLabel);
    
    formLayout->addStretch();
    
    // 布局
    mainLayout->addLayout(leftLayout, 1);
    mainLayout->addWidget(m_timezoneGroup, 1);
    
    // 连接信号
    connect(m_addButton, &QPushButton::clicked, this, &SettingsDialog::onAddTimezone);
    connect(m_removeButton, &QPushButton::clicked, this, &SettingsDialog::onRemoveTimezone);
    connect(m_upButton, &QPushButton::clicked, this, [this]() {
        if (m_currentTimezoneIndex > 0) {
            m_timezoneConfigs.move(m_currentTimezoneIndex, m_currentTimezoneIndex - 1);
            updateTimezoneList();
            m_timezoneList->setCurrentRow(m_currentTimezoneIndex - 1);
        }
    });
    connect(m_downButton, &QPushButton::clicked, this, [this]() {
        if (m_currentTimezoneIndex >= 0 && m_currentTimezoneIndex < m_timezoneConfigs.size() - 1) {
            m_timezoneConfigs.move(m_currentTimezoneIndex, m_currentTimezoneIndex + 1);
            updateTimezoneList();
            m_timezoneList->setCurrentRow(m_currentTimezoneIndex + 1);
        }
    });
    
    connect(m_timezoneList, &QListWidget::currentRowChanged, this, &SettingsDialog::onTimezoneSelectionChanged);
    connect(m_nameEdit, &QLineEdit::textChanged, this, &SettingsDialog::onTimezoneNameChanged);
    connect(m_timezoneCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SettingsDialog::onTimezoneChanged);
    connect(m_showSecondsCheckBox, &QCheckBox::toggled, this, &SettingsDialog::onShowSecondsToggled);
    connect(m_use24HourFormatCheckBox, &QCheckBox::toggled, this, &SettingsDialog::onUse24HourFormatToggled);
    connect(m_fontSizeSpinBox, QOverload<int>::of(&QSpinBox::valueChanged), this, &SettingsDialog::onFontSizeChanged);
    connect(m_textColorButton, &QPushButton::clicked, this, &SettingsDialog::onTextColorClicked);
    connect(m_backgroundColorButton, &QPushButton::clicked, this, &SettingsDialog::onBackgroundColorClicked);
}

void SettingsDialog::updateTimezoneList()
{
    SCOPE_LOG();
    m_timezoneList->clear();
    for (const TimezoneConfig &config : m_timezoneConfigs) {
        m_timezoneList->addItem(config.getDisplayName());
    }
}

void SettingsDialog::updateTimezoneForm()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex < 0 || m_currentTimezoneIndex >= m_timezoneConfigs.size()) {
        m_timezoneGroup->setEnabled(false);
        return;
    }
    
    m_timezoneGroup->setEnabled(true);
    loadTimezoneData();
}

void SettingsDialog::loadTimezoneData()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex < 0 || m_currentTimezoneIndex >= m_timezoneConfigs.size()) {
        return;
    }
    
    const TimezoneConfig &config = m_timezoneConfigs[m_currentTimezoneIndex];
    
    m_nameEdit->setText(config.name);
    
    // 设置时区选择
    QString timezoneId = config.getTimezoneId();
    for (int i = 0; i < m_timezoneCombo->count(); ++i) {
        if (m_timezoneCombo->itemData(i).toString() == timezoneId) {
            m_timezoneCombo->setCurrentIndex(i);
            break;
        }
    }
    
    m_showSecondsCheckBox->setChecked(config.showSeconds);
    m_use24HourFormatCheckBox->setChecked(config.use24HourFormat);
    m_fontSizeSpinBox->setValue(config.fontSize);
    
    m_currentTextColor = config.textColor;
    m_currentBackgroundColor = config.backgroundColor;
    
    updatePreview();
}

void SettingsDialog::saveTimezoneData()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex < 0 || m_currentTimezoneIndex >= m_timezoneConfigs.size()) {
        return;
    }
    
    TimezoneConfig &config = m_timezoneConfigs[m_currentTimezoneIndex];
    
    config.name = m_nameEdit->text();
    config.timezone = QTimeZone(m_timezoneCombo->currentData().toString().toUtf8());
    config.showSeconds = m_showSecondsCheckBox->isChecked();
    config.use24HourFormat = m_use24HourFormatCheckBox->isChecked();
    config.fontSize = m_fontSizeSpinBox->value();
    config.textColor = m_currentTextColor;
    config.backgroundColor = m_currentBackgroundColor;
}

void SettingsDialog::updatePreview()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex < 0 || m_currentTimezoneIndex >= m_timezoneConfigs.size()) {
        return;
    }
    
    const TimezoneConfig &config = m_timezoneConfigs[m_currentTimezoneIndex];
    
    // 生成预览文本
    QDateTime now = QDateTime::currentDateTime();
    QDateTime localTime = now.toTimeZone(config.timezone);
    QString timeFormat = config.use24HourFormat ? 
        (config.showSeconds ? "hh:mm:ss" : "hh:mm") :
        (config.showSeconds ? "h:mm:ss AP" : "h:mm AP");
    QString timeText = localTime.time().toString(timeFormat);
    
    // 设置预览样式
    QString styleSheet = QString(
        "QLabel {"
        "    background-color: rgba(%1, %2, %3, %4);"
        "    color: rgb(%5, %6, %7);"
        "    font-size: %8px;"
        "    font-weight: bold;"
        "    border: 1px solid gray;"
        "}"
    ).arg(m_currentBackgroundColor.red())
     .arg(m_currentBackgroundColor.green())
     .arg(m_currentBackgroundColor.blue())
     .arg(m_currentBackgroundColor.alpha())
     .arg(m_currentTextColor.red())
     .arg(m_currentTextColor.green())
     .arg(m_currentTextColor.blue())
     .arg(config.fontSize);
    
    m_previewLabel->setStyleSheet(styleSheet);
    m_previewLabel->setText(QString("%1\n%2").arg(config.name).arg(timeText));
}

void SettingsDialog::onAddTimezone()
{
    SCOPE_LOG();
    TimezoneConfig newConfig;
    newConfig.name = "新时区";
    newConfig.timezone = QTimeZone::systemTimeZone();
    newConfig.showSeconds = true;
    newConfig.use24HourFormat = true;
    newConfig.fontSize = 20;
    newConfig.textColor = Qt::white;
    newConfig.backgroundColor = QColor(0, 0, 0, 150);
    
    m_timezoneConfigs.append(newConfig);
    updateTimezoneList();
    m_timezoneList->setCurrentRow(m_timezoneConfigs.size() - 1);
}

void SettingsDialog::onRemoveTimezone()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex < 0 || m_currentTimezoneIndex >= m_timezoneConfigs.size()) {
        return;
    }
    
    if (m_timezoneConfigs.size() <= 1) {
        QMessageBox::information(this, "提示", "至少需要保留一个时区！");
        return;
    }
    
    m_timezoneConfigs.removeAt(m_currentTimezoneIndex);
    updateTimezoneList();
    
    if (m_timezoneConfigs.isEmpty()) {
        m_currentTimezoneIndex = -1;
    } else if (m_currentTimezoneIndex >= m_timezoneConfigs.size()) {
        m_currentTimezoneIndex = m_timezoneConfigs.size() - 1;
    }
    
    updateTimezoneForm();
}

void SettingsDialog::onTimezoneSelectionChanged()
{
    SCOPE_LOG();
    m_currentTimezoneIndex = m_timezoneList->currentRow();
    updateTimezoneForm();
}

void SettingsDialog::onTimezoneNameChanged()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex >= 0) {
        saveTimezoneData();
        updateTimezoneList();
        updatePreview();
    }
}

void SettingsDialog::onTimezoneChanged()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex >= 0) {
        saveTimezoneData();
        updatePreview();
    }
}

void SettingsDialog::onShowSecondsToggled()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex >= 0) {
        saveTimezoneData();
        updatePreview();
    }
}

void SettingsDialog::onUse24HourFormatToggled()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex >= 0) {
        saveTimezoneData();
        updatePreview();
    }
}

void SettingsDialog::onFontSizeChanged()
{
    SCOPE_LOG();
    if (m_currentTimezoneIndex >= 0) {
        saveTimezoneData();
        updatePreview();
    }
}

void SettingsDialog::onTextColorClicked()
{
    SCOPE_LOG();
    QColor color = QColorDialog::getColor(m_currentTextColor, this, "选择文字颜色");
    if (color.isValid()) {
        m_currentTextColor = color;
        if (m_currentTimezoneIndex >= 0) {
            saveTimezoneData();
            updatePreview();
        }
    }
}

void SettingsDialog::onBackgroundColorClicked()
{
    SCOPE_LOG();
    QColor color = QColorDialog::getColor(m_currentBackgroundColor, this, "选择背景颜色");
    if (color.isValid()) {
        m_currentBackgroundColor = color;
        if (m_currentTimezoneIndex >= 0) {
            saveTimezoneData();
            updatePreview();
        }
    }
}

void SettingsDialog::onOpacityChanged()
{
    SCOPE_LOG();
    // 这个槽函数在setupGeneralTab中已经连接
}

void SettingsDialog::onAlwaysOnTopToggled()
{
    SCOPE_LOG();
    // 这个槽函数在setupGeneralTab中已经连接
}

void SettingsDialog::onApply()
{
    SCOPE_LOG();
    emit settingsChanged();
}

void SettingsDialog::onOK()
{
    SCOPE_LOG();
    emit settingsChanged();
    accept();
}

void SettingsDialog::onCancel()
{
    SCOPE_LOG();
    reject();
}
