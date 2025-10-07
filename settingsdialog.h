#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QListWidgetItem>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QCheckBox>
#include <QColorDialog>
#include <QGroupBox>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QTabWidget>
#include <QSlider>
#include <QButtonGroup>
#include <QRadioButton>
#include "timezoneconfig.h"

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = nullptr);
    ~SettingsDialog();

    void setTimezoneConfigs(const QList<TimezoneConfig> &configs);
    QList<TimezoneConfig> getTimezoneConfigs() const;
    
    void setOpacity(int opacity);
    int getOpacity() const;
    
    void setAlwaysOnTop(bool alwaysOnTop);
    bool getAlwaysOnTop() const;

signals:
    void settingsChanged();

private slots:
    void onAddTimezone();
    void onRemoveTimezone();
    void onTimezoneSelectionChanged();
    void onTimezoneNameChanged();
    void onTimezoneChanged();
    void onShowSecondsToggled();
    void onUse24HourFormatToggled();
    void onFontSizeChanged();
    void onTextColorClicked();
    void onBackgroundColorClicked();
    void onOpacityChanged();
    void onAlwaysOnTopToggled();
    void onApply();
    void onOK();
    void onCancel();

private:
    void setupUI();
    void setupGeneralTab();
    void setupTimezoneTab();
    void updateTimezoneList();
    void updateTimezoneForm();
    void loadTimezoneData();
    void saveTimezoneData();
    void updatePreview();
    
    // UI组件
    QTabWidget *m_tabWidget;
    
    // 常规设置标签页
    QWidget *m_generalTab;
    QSlider *m_opacitySlider;
    QLabel *m_opacityLabel;
    QCheckBox *m_alwaysOnTopCheckBox;
    
    // 时区设置标签页
    QWidget *m_timezoneTab;
    QListWidget *m_timezoneList;
    QPushButton *m_addButton;
    QPushButton *m_removeButton;
    QPushButton *m_upButton;
    QPushButton *m_downButton;
    
    // 时区编辑表单
    QGroupBox *m_timezoneGroup;
    QLineEdit *m_nameEdit;
    QComboBox *m_timezoneCombo;
    QCheckBox *m_showSecondsCheckBox;
    QCheckBox *m_use24HourFormatCheckBox;
    QSpinBox *m_fontSizeSpinBox;
    QPushButton *m_textColorButton;
    QPushButton *m_backgroundColorButton;
    QLabel *m_previewLabel;
    
    // 按钮
    QPushButton *m_applyButton;
    QPushButton *m_okButton;
    QPushButton *m_cancelButton;
    
    // 数据
    QList<TimezoneConfig> m_timezoneConfigs;
    int m_currentTimezoneIndex;
    int m_opacity;
    bool m_alwaysOnTop;
    
    // 颜色对话框
    QColorDialog *m_colorDialog;
    QColor m_currentTextColor;
    QColor m_currentBackgroundColor;
};

#endif // SETTINGSDIALOG_H
