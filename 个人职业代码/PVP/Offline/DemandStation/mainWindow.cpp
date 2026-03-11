#include "mainWindow.h"
#include <QStackedWidget>
#include <QMouseEvent>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include "LoginWidget.h"
#include "TCPMgr.h"
#include "UDPBroadCaster.h"
#include "HeroZoneWindow.h"
#include "Titlebar.h"
#include "SignalSend.h"
#include "JsonTool.h"
#include "Global.h"
#include "ThreadPool.h"
#include "Macro.h"
#include "UserMgr.h"
#include "DeviceList.h"


mainWindow::mainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    m_pages = new QStackedWidget(this);
    setCentralWidget(m_pages);

    _LoginWidget = new LoginWidget(this);
    
    // m_pages->addWidget(_LoginWidget);
    //m_pages->setCurrentWidget(_LoginWidget);

    /*setFixedSize(_LoginWidget->size());*/

    setWindowTitle(u8"离线版");

    BindSlots();

    LoadDevicesData();

    SlotSwitchToHeroZoneWidget();

    // 从本地读取数据



    // hide();
    // InitThreadPool();                                                                  // 初始化线程池
}

mainWindow::~mainWindow()
{
    if (th)
    {
        th->quit();
        th->wait();
        th->deleteLater();
    }
}

void mainWindow::BindSlots()
{
    connect(TCPMgr::Instance().get(), &TCPMgr::SigLoginSuccess, this, &mainWindow::SlotSwitchToHeroZoneWidget);
    connect(TCPMgr::Instance().get(), &TCPMgr::SigConnectClose, this, &mainWindow::SlotSwitchToLoginWidget);
}

// 启动组播
void mainWindow::StartBroadCast()
{
    th = new QThread;
    worker = new UDPBroadCaster;
    worker->moveToThread(th);

    QObject::connect(th, &QThread::started, worker, &UDPBroadCaster::Start);
    th->start();
}

void mainWindow::StopBroadCast()
{
    if (th)
    {
        th->quit();
        th->wait();
        th->deleteLater();
        th = nullptr;
    }
}

void mainWindow::mousePressEvent(QMouseEvent* event)
{
    QMainWindow::mousePressEvent(event);
    if (event->button() == Qt::LeftButton)
    {
        QPoint pos = event->globalPos();
        emit SignalSend::Instance()->SigMouseClickedFromMainWindow(pos);
    }
}

void mainWindow::SetFrameless(bool on)
{
    // 只切换是否无边框，其它保持默认
    setWindowFlag(Qt::FramelessWindowHint, on);

    // 登录页通常需要系统菜单/最小化/关闭按钮，游戏页则不需要
    setWindowFlag(Qt::WindowSystemMenuHint, !on);
    setWindowFlag(Qt::WindowMinMaxButtonsHint, !on);
    setWindowFlag(Qt::WindowCloseButtonHint, true);

    // 重新显示以应用新 flags（很重要）
    if (isVisible()) showNormal(); else show();
}

void mainWindow::InitThreadPool()
{
    threadPool = new ThreadPool(MAX_THREAD_COUNT, this);
    MoveTcpToThread();
}

void mainWindow::MoveTcpToThread()
{
    threadPool->moveToThreadPool(TCPMgr::Instance().get());
}

void mainWindow::LoadDevicesData()
{
    QJsonDocument doc;
    bool ret = JsonTool::Instance()->readJsonFile(DevicesConfigPath, doc);
    if (!ret)
    {
        qDebug() << u8"读取设备配置文件失败";
        return;
    }

    QJsonObject root = doc.object();

    QMap<QString, QString> devicesMap;

    QJsonArray devicesArray = root["devices"].toArray();
    for (int i = 0; i < devicesArray.size(); i++)
    {
        QJsonObject deviceObj = devicesArray[i].toObject();

        // 获取对象中的所有键（设备序列号）
        QStringList keys = deviceObj.keys();
        if (!keys.isEmpty()) {
            QString deviceSerial = keys.first(); // 第一个键就是设备序列号
            QString deviceValue = deviceObj[deviceSerial].toString();

            devicesMap[deviceSerial] = deviceValue;

            qDebug() << u8"设备序列号:" << deviceSerial << u8"值:" << deviceValue;
        }
    }

    UserInfo userinfo;
    userinfo.UserName = "Offline";
    userinfo.Password = "123456";
    userinfo.DeviceList = devicesMap;
    userinfo.CurrDeviceCount = root["CurrDeviceCount"].toInt();
    userinfo.MaxDeviceCount = root["MaxDeviceCount"].toInt();

    qDebug() << u8"当前设备数量:" << userinfo.CurrDeviceCount << u8"最大设备数量:" << userinfo.MaxDeviceCount;

    // 保存用户信息
    UserMgr::Instance()->setUserInfo(userinfo);
    DeviceList::Instance()->addDeviceIDList(devicesMap);
}

void mainWindow::SlotSwitchToLoginWidget()
{
    // 有边框
    SetFrameless(false);
    setAutoFillBackground(true);                                // 登录页一般不需要透明背景

    // 停止组播
    StopBroadCast();

    // 清除配置文件
    JsonTool::Instance()->clearJsonFile(LoginConfigPath);

    // 切换界面
    m_pages->removeWidget(_HeroZone);
    _HeroZone->deleteLater();
    _HeroZone = nullptr;

    // 清空用户数据
    UserMgr::Instance()->ClearUser();
    DeviceList::Instance()->ClearDeviceList();

    m_pages->setCurrentWidget(_LoginWidget);
    emit _LoginWidget->sig_connect_tcp();
    _LoginWidget->EnableBtn(true);

    setFixedSize(_LoginWidget->size());

    qDebug() << "Switch to LoginWidget";
}

void mainWindow::SlotSwitchToHeroZoneWidget()
{
    if (_HeroZone == nullptr)
    {
        _HeroZone = new HeroZoneWindow(this);
        m_pages->addWidget(_HeroZone);
    }

    // 无边框 + 自绘背景
    SetFrameless(true);
    setAutoFillBackground(false);

    m_pages->setCurrentWidget(_HeroZone);

    // 获取标题栏
    TitleBar* title = _HeroZone->GetTitle();
    connect(title, &TitleBar::minimizeRequested, this, &QWidget::showMinimized);                                // 最小化
    connect(title, &TitleBar::closeRequested, this, &mainWindow::CloseWidget);                                  // 关闭

    setFixedSize(QSize(1100, 800));
    show();
    StartBroadCast();
}

void mainWindow::CloseWidget()
{
    TCPMgr::Instance()->SetInitiateDisCon(true);                                                                // 主动断开连接
    StopBroadCast();
    close();
}