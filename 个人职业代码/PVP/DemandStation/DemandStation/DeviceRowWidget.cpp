#include "DeviceRowWidget.h"
#include <QHBoxLayout>
#include <QCheckBox>
#include <QLineEdit>
#include <QLabel>
#include <QTimer>
#include <QTimeEdit>
#include <QToolButton>
#include <QIcon>
#include <QComboBox>
#include <QMouseEvent>
#include "Macro.h"
#include "SignalSend.h"
#include "BaseLineEdit.h"
#include "DeviceList.h"

DeviceRowWidget::DeviceRowWidget(QWidget* parent) : QWidget(parent) 
{
    BuildUI();

    connect(m_cb, &QCheckBox::toggled, this, [this](bool on) {  DeviceList::Instance()->updateDeviceSelected(m_id, on); });
}

void DeviceRowWidget::BuildUI()
{
    setFixedHeight(40);
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(8, 4, 8, 4);
    lay->setSpacing(8);
    
    InitIconBtn();
    InitCheckBox();                                                                                             // 初始化勾选框
    InitOnlineStateLight();                                                                                     // 初始化在线状态灯
    InitNameEdit();                                                                                             // 初始化名称编辑框
    InitGameTimeEdit();                                                                                         // 初始化游戏开始累计时间框
    InitClearTimeBtn();                                                                                         // 初始化清零时间按钮
    InitRemoveDeviceBtn();                                                                                      // 初始化移除设备按钮
    InitTeamComboBox();
    InitPlayTimeEdit();

    lay->addWidget(m_cb, 0, Qt::AlignVCenter);
    lay->addWidget(m_lamp, 0, Qt::AlignVCenter);
    lay->addWidget(m_deviceIcon, 0, Qt::AlignVCenter);
    lay->addWidget(m_name, 1);                                                                                  // 占据剩余的所有空间
    lay->addWidget(m_teamComboBox, 0, Qt::AlignVCenter);
    lay->addWidget(m_playTimeEdit, 0, Qt::AlignVCenter);
    lay->addWidget(m_gameTimeEdit, 0, Qt::AlignVCenter);
    lay->addWidget(m_clearTimeBtn, 0, Qt::AlignVCenter);
    lay->addWidget(m_removeDeviceBtn, 0, Qt::AlignVCenter);
}

void DeviceRowWidget::InitIconBtn()
{
    m_deviceIcon = new QToolButton(this);
    m_deviceIcon->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_deviceIcon->setAutoRaise(true);

    m_deviceIcon->setIcon(QIcon(":/demand/Images/DeviceIcon.png"));
    m_deviceIcon->setIconSize(QSize(18, 18));                                         // ← 真正控制图标大小

    m_deviceIcon->setFixedSize(28, 28);                                               // 给图标留点内边距
    m_deviceIcon->setCursor(Qt::PointingHandCursor);
    m_deviceIcon->setFocusPolicy(Qt::NoFocus);

    m_deviceIcon->setStyleSheet(
        "QToolButton:hover{ background:rgba(255,255,255,120); }"
        "QToolButton:pressed{ background:rgba(255,255,255,180); }"
    );
}

void DeviceRowWidget::InitCheckBox()
{
    // 勾选框控件
    m_cb = new QCheckBox(this);
    m_cb->setText(QString());
    m_cb->setCursor(Qt::PointingHandCursor);
    m_cb->setFocusPolicy(Qt::NoFocus);                                                                          // 不允许获取焦点,键盘方式不会获取到焦点
    m_cb->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_cb->setChecked(true);

    QString checkboxStyle(R"(
        QCheckBox { spacing: 8px; color: #A9A9A9; }
        QCheckBox::indicator {
            width: 18px; height: 18px; border-radius: 9px;
            border: 1px solid rgba(255,255,255,0.35);
            background: rgba(255,255,255,0.08);
        }

		/* 选中：带绿色勾的框 */
		QCheckBox::indicator:checked 
		{
		    image: url(:/demand/Images/Login/BoxCheck.png);
		}
)");
    m_cb->setStyleSheet(checkboxStyle);
}

void DeviceRowWidget::InitOnlineStateLight()
{
    // 在线状态灯（绿=在线，红=离线）
    m_lamp = new QFrame(this);
    m_lamp->setFixedSize(14, 14);
    m_lamp->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_lamp->setToolTip(u8"离线");                                                                                     // 初始
    // 先给个默认红色
    m_lamp->setStyleSheet("QFrame{ background:#FF4D4F; border:1px solid rgba(0,0,0,80); border-radius:7px; }");
}

void DeviceRowWidget::InitNameEdit()
{
    m_name = new BaseLineEdit(LETpye::LE_Nick, DEVICE_DEFAULT_NAME, this);
    connect(m_name, &BaseLineEdit::SigEditFinish, this, &DeviceRowWidget::editFinished);
}

void DeviceRowWidget::InitGameTimeEdit()
{
    // 显示 HH:mm:ss，仅显示不可手动编辑
    m_gameTimeEdit = new QTimeEdit(QTime(0, 0, 0), this);
    m_gameTimeEdit->setDisplayFormat("HH:mm:ss");
    m_gameTimeEdit->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_gameTimeEdit->setReadOnly(true);
    m_gameTimeEdit->setFixedHeight(28);
    m_gameTimeEdit->setFixedWidth(100);
    m_gameTimeEdit->setFocusPolicy(Qt::NoFocus);
    m_gameTimeEdit->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);                              // 关键：不让布局拉伸
    m_gameTimeEdit->setToolTip(u8"游戏累计时间");
    m_gameTimeEdit->setStyleSheet(
        "QTimeEdit{ color:#EAF0F6; "
        " border:1px solid rgba(255,255,255,55); border-radius:6px;"
        " padding:0 6px; min-width:0; }"
    );

    // 1s 计时器
    m_gameTimer = new QTimer(this);
    m_gameTimer->setInterval(1000);
    connect(m_gameTimer, &QTimer::timeout, this, [this] 
        {
            ++m_elapsedSec;

            // 更新显示
            const QTime t = QTime(0, 0, 0).addSecs(int(m_elapsedSec));
            m_gameTimeEdit->setTime(t);

            // 到阈值：清零并发退出信号，停止计时（等待外层处理）
            if (m_elapsedSec >= GAME_PLAY_TIME_LIMIT)
            {
                m_gameTimer->stop();
                m_elapsedSec = 0;
                m_gameTimeEdit->setTime(QTime(0, 0, 0));
                emit SignalSend::Instance()->SigNotifyGameExit(m_id);
            }
        });
}

void DeviceRowWidget::InitClearTimeBtn()
{
    m_clearTimeBtn = new QToolButton(this);
    m_clearTimeBtn->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_clearTimeBtn->setAutoRaise(true);

    m_clearTimeBtn->setIcon(QIcon(":/demand/Images/ClearTimer.png"));
    m_clearTimeBtn->setIconSize(QSize(18, 18));                                         // ← 真正控制图标大小
    m_clearTimeBtn->setToolTip(u8"清零");

    m_clearTimeBtn->setFixedSize(28, 28);                                               // 给图标留点内边距
    m_clearTimeBtn->setCursor(Qt::PointingHandCursor);
    m_clearTimeBtn->setFocusPolicy(Qt::NoFocus);

    m_clearTimeBtn->setStyleSheet(
        "QToolButton:hover{ background:rgba(255,255,255,120); }"
        "QToolButton:pressed{ background:rgba(255,255,255,180); }"
    );

    connect(m_clearTimeBtn, &QToolButton::clicked, this, [this] { resetTiming(); });
}

void DeviceRowWidget::InitRemoveDeviceBtn()
{
    m_removeDeviceBtn = new QToolButton(this);
    m_removeDeviceBtn->setToolButtonStyle(Qt::ToolButtonIconOnly);
    m_removeDeviceBtn->setAutoRaise(true);

    m_removeDeviceBtn->setIcon(QIcon(":/demand/Images/RemoveDevice.png"));
    m_removeDeviceBtn->setIconSize(QSize(18, 18));                                         // ← 真正控制图标大小
    m_removeDeviceBtn->setToolTip(u8"移除设备");

    m_removeDeviceBtn->setFixedSize(28, 28);                                               // 给图标留点内边距
    m_removeDeviceBtn->setCursor(Qt::PointingHandCursor);
    m_removeDeviceBtn->setFocusPolicy(Qt::NoFocus);

    m_removeDeviceBtn->setStyleSheet(
        "QToolButton:hover{ background:rgba(255,255,255,120); }"
        "QToolButton:pressed{ background:rgba(255,255,255,180); }"
    );

    connect(m_removeDeviceBtn, &QToolButton::clicked, this, [this] { emit SigRemoveDeviceRequest(m_id); });
}

void DeviceRowWidget::InitTeamComboBox()
{
    // 队伍选择框
    m_teamComboBox = new QComboBox(this);
    m_teamComboBox->setFixedHeight(28);
    m_teamComboBox->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_teamComboBox->setFocusPolicy(Qt::NoFocus);
    m_teamComboBox->setStyleSheet(
        "QComboBox {"
        "    border: 1px solid rgba(255,255,255,55);"
        "    border-radius: 6px;"
        "    padding: 0 6px;"
        "    min-width: 0;"
        "    background-color: transparent;"
        "    color: #E0E0E0;"
        "    text-align: center;"  // 主控件文本居中
        "}"
        "QComboBox:hover {"
        "    background-color: #2D2D2D;"
        "}"
        "QComboBox:focus {"
        "    border: 1px solid #10A4FF;"
        "}"
        "QComboBox QAbstractItemView {"
        "    background-color: transparent;"
        "    color: #E0E0E0;"
        "    selection-background-color: #2D2D2D;"
        "    outline: none;"
        "    border: 1px solid rgba(255,255,255,55);"
        "    border-radius: 4px;"
        "}"
        "QComboBox QAbstractItemView::item {"
        "    height: 28px;"
        "    min-height: 28px;"
        "    padding: 0 8px;"
        "    background-color: transparent;"
        "    text-align: center;"  // 下拉项文本水平居中
        "}"
        "QComboBox QAbstractItemView::item:selected {"
        "    background-color: #2D2D2D;"
        "}"
    );
    // 队伍选择框内容
    QStringList teams = { "Red", "Blue"};
    m_teamComboBox->addItems(teams);

    connect(m_teamComboBox, &QComboBox::currentTextChanged, this, [this](const QString& text) { emit SignalSend::Instance()->SigTeamChange(m_id, text); });
}

// 允许编辑游玩时间
void DeviceRowWidget::InitPlayTimeEdit()
{
    m_playTimeEdit = new BaseLineEdit(LETpye::LE_PlayTime, u8"5分钟请输入5", this);
    connect(m_playTimeEdit, &BaseLineEdit::SigEditFinish, this, &DeviceRowWidget::editFinished);
}

void DeviceRowWidget::setInfo(const DeviceInfo& info) 
{
    m_id = info.id;
    m_cb->setChecked(info.selected);
    m_isInstalled = info.is_installed;
    if (!m_name->isEditing())
    {
        m_name->setText(info.name);
    }
    if (!m_playTimeEdit->isEditing())
    {
        m_playTimeEdit->setText(info.play_time);
    }

    m_teamComboBox->setCurrentText(info.team_name);

    setOnline(info.online);
    m_elapsedSec = info.game_total_time;
}

DeviceInfo DeviceRowWidget::info() const 
{
    QString tema_name = m_teamComboBox->currentText();
    return DeviceInfo{ m_id, m_name->text().trimmed(), m_playTimeEdit->text().trimmed(), tema_name, true, m_cb->isChecked() , m_online, m_elapsedSec };
}

void DeviceRowWidget::setOnline(bool online)
{
    m_online = online;
    const char* color = online ? "#37D978" : "#FF4D4F";                                                             // 绿 / 红
    m_lamp->setStyleSheet(QString("QFrame{ background:%1; border:1px solid rgba(0,0,0,80); border-radius:7px; }")
        .arg(color));
    m_lamp->setToolTip(online ? u8"在线" : u8"离线");
}

void DeviceRowWidget::startTiming()
{
    m_elapsedSec = 0;
    if (m_gameTimeEdit) 
        m_gameTimeEdit->setTime(QTime(0, 0, 0));
    if (m_gameTimer && !m_gameTimer->isActive()) 
        m_gameTimer->start();
}

void DeviceRowWidget::pauseTiming()
{
    if (m_gameTimer) 
        m_gameTimer->stop();
}

void DeviceRowWidget::resetTiming()
{
    if (m_gameTimer) 
        m_gameTimer->stop();
    m_elapsedSec = 0;
    
    if (m_gameTimeEdit) 
        m_gameTimeEdit->setTime(QTime(0, 0, 0));

    emit SignalSend::Instance()->SigNotifyClientStopGame(info(), INFINITE_WAR_GAME_NAME); // 停止游戏
}