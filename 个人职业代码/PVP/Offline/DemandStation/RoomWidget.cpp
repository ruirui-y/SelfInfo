#include "RoomWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QDebug>
#include <QPushButton>
#include <QProcess>
#include "DeviceListWidget.h"
#include "Macro.h"
#include "Global.h"
#include "UserMgr.h"
#include "TipWidget.h"
#include "SignalSend.h"
#include "DeviceRowWidget.h"


static QString StyleStr(R"(
/* 按钮 */        
QPushButton 
{
	color: #FFFFFF; font-weight: 400; font-size: 20px;
    border: none; border-radius: 10px;
    background-position: center; background-repeat: no-repeat;
}

QPushButton
{
	background-image: url(:/demand/Images/NormalBtn.png);
}

QPushButton:hover 
{
	background-image: url(:/demand/Images/HoverBtn.png);
}
QPushButton:pressed 
{
    background-image: url(:/demand/Images/PressBtn.png);
    margin-top: 2px;                /* 整个按钮向下“压”2px */
    margin-bottom: 0px;
}
)");

static QFont titleFont(int px) { QFont f; f.setPixelSize(px); f.setBold(true); return f; }

RoomWidget::RoomWidget(QWidget* parent) : QWidget(parent) 
{
    setAttribute(Qt::WA_StyledBackground, true);
    m_gameName = INFINITE_WAR_GAME_NAME;

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(28, 28, 28, 24);
    root->setSpacing(16);

    // 顶部：头显数量
    title = new QLabel(QStringLiteral("头显数量 (2/6)"), this);
    title->setFont(titleFont(20));
    title->setStyleSheet("color:#FFFFFF;");
    root->addWidget(title);

    // 表头
    {
        auto* head = new QWidget(this);
        auto* h = new QHBoxLayout(head);
        h->setContentsMargins(20, 0, 10, 0);
        h->setSpacing(12);

        auto* lh = new QLabel(QStringLiteral("头显"), head);
        lh->setStyleSheet("color: rgba(255,255,255,0.85); font-size:16px;");

        auto* vline = new QFrame(head);
        vline->setFrameShape(QFrame::VLine);
        vline->setStyleSheet("color: rgba(255,255,255,0.15);");
        vline->setFixedHeight(20);

        auto* rh = new QLabel(QStringLiteral("游戏启动时间"), head);
        rh->setStyleSheet("color: rgba(255,255,255,0.85); font-size:16px;");

        auto* deviceCommang = new QLabel(QStringLiteral("设备管理"), head);
        deviceCommang->setStyleSheet("color: rgba(255,255,255,0.85); font-size:16px;");

        h->addWidget(lh, 1);
        h->addWidget(vline);
        h->addWidget(rh, 1, Qt::AlignRight);
        h->addSpacing(10);
        h->addWidget(deviceCommang, 0, Qt::AlignRight);

        head->setStyleSheet("background:transparent;");
        root->addWidget(head);
    }

    // 设备列表
    m_deviceList = new DeviceListWidget(this);
    root->addWidget(m_deviceList, 1);
    connect(m_deviceList, &DeviceListWidget::sigUpdataDeviceCount, this, &RoomWidget::UpdateTitle);

    // 底部按钮
    QWidget* buttonWidget = new QWidget(this);
    QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setContentsMargins(0, 0, 0, 0);
    buttonLayout->setSpacing(0);
    buttonWidget->setObjectName("buttonWidget");

    QPushButton* startBtn = new QPushButton(buttonWidget);
    startBtn->setObjectName("StartBtn");
    startBtn->setText(u8"开始游戏");
    startBtn->setFixedSize(200, 60);
    startBtn->setStyleSheet(StyleStr);
    startBtn->setCursor(Qt::PointingHandCursor);

    connect(startBtn, &QPushButton::clicked, this, &RoomWidget::StartGame);

    buttonLayout->addWidget(startBtn, 0, Qt::AlignCenter);
    root->addWidget(buttonWidget);
    UpdateTitle();
}

void RoomWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    QPixmap bg(":/demand/Images/roomBg.png");                                                                 // 换成你的背景
    if (!bg.isNull())
        p.drawPixmap(rect(), bg);
}

void RoomWidget::UpdateTitle()
{
    UserInfo userinfo = UserMgr::Instance()->getUserInfo();
    title->setText(QStringLiteral("玩家数量 (%1/%2)").arg(m_deviceList->DeviceCount()).arg(userinfo.MaxDeviceCount));
    qDebug() << "UpdateTitle: " << title->text();
}

void RoomWidget::StartGame()
{
    // 启动游戏之前确保是否启动window程序
    bool bisStart = TipWidget::confirm(m_deviceList, QString::fromLocal8Bit("是否需要启动win游戏包？"));

    // 先检查是否有选中的设备
    if (m_deviceList->selectedDevices().count() == 0)
    {
        return;
    }

    // 在检查设备是否都在线
    if (m_deviceList->onlineDevices().count() == 0)
    {
        return;
    }

    if (bisStart)
    {
        // 启动Windows的游戏
        QProcess process;
        if (m_gameName == INFINITE_WAR_GAME_NAME)
        {
            process.start(PvPBatPath);
        }
        process.waitForFinished();
    }

    // 遍历所有选中的设备进行游戏的启动
    for (DeviceInfo device : m_deviceList->selectedDevices())
    {
        // 1.获取用户ID
        QString deviceID = device.id;

        // 2.获取用户名
        QList<QString> devices = UserMgr::Instance()->GetUserDevices();
        if (!devices.contains(deviceID))
        {
            DeviceRowWidget* row = m_deviceList->findRowById(deviceID);
            qDebug() << "User not found for device " << deviceID;
            TipWidget::showTip(row, QString::fromLocal8Bit("设备列表中不包含该设备，请检查设备是否成功注册"));
            continue;
        }

        if (device.online)
        {
            emit SignalSend::Instance()->SigNotifyClientStartGame(device, m_gameName);
        }
    }
}