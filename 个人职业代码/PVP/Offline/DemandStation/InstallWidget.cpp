#include "InstallWidget.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QScrollArea>
#include <QFrame>
#include <QGridLayout>
#include <QJsonObject>
#include <QJsonDocument>
#include <QJsonArray>
#include <QProgressBar>
#include <QGraphicsDropShadowEffect>
#include "Macro.h"
#include "ADBTools.h"
#include "Global.h"
#include "JsonTool.h"
#include "TipWidget.h"
#include "UserMgr.h"
#include "TCPMgr.h"
#include "SignalSend.h"
#include "DeviceList.h"


InstallWidget::InstallWidget(QWidget* parent)
    : QWidget(parent)
{
    setObjectName("InstallWidget");
    setStyleSheet(styleSheet());

    // 垂直布局
    root = new QVBoxLayout(this);
    root->setContentsMargins(24, 24, 24, 24);
    root->setSpacing(12);

    // 表头
    auto* header = new QWidget(this);
    buildHeader(header);
    root->addWidget(header);

    // 分隔线
    auto* line = new QFrame(this);
    line->setObjectName("Divider");
    line->setFrameShape(QFrame::HLine);
    line->setFixedHeight(1);
    root->addWidget(line);

    // 列表（滚动）
    auto* area = new QScrollArea(this);
    area->setFrameShape(QFrame::NoFrame);
    area->setWidgetResizable(true);
    area->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    m_listWrap = new QWidget(area);
    auto* listLay = new QVBoxLayout(m_listWrap);
    listLay->setContentsMargins(0, 12, 0, 0);
    listLay->setSpacing(10);
    area->setWidget(m_listWrap);

    root->addWidget(area, 1);

    populate();
}

void InstallWidget::buildHeader(QWidget* parent)
{
    parent->setObjectName("Header");
    auto* hBoxLayout = new QHBoxLayout(parent);
    hBoxLayout->setContentsMargins(15, 0, 30, 0);

    auto* name = new QLabel(QStringLiteral("游戏名称"), parent);
    auto* version = new QLabel(QStringLiteral("版本"), parent);
    auto* size = new QLabel(QStringLiteral("地图尺寸"), parent);
    auto* installed = new QLabel(QStringLiteral("安装设置"), parent);

    name->setObjectName("HeaderText");
    version->setObjectName("HeaderText");
    size->setObjectName("HeaderText");
    installed->setObjectName("HeaderText");

    hBoxLayout->addWidget(name, 10);
    hBoxLayout->addSpacing(10);
    hBoxLayout->addWidget(version,5);
    hBoxLayout->addWidget(size,4);
    hBoxLayout->addSpacing(20);
    hBoxLayout->addWidget(installed);
}

void InstallWidget::populate()
{
    QVector<GameItemData> list = {
        { ":/demand/Images/Icon.png", QStringLiteral("PVP"), "1.16.1", "3mx6m"}
    };

    auto* listLay = qobject_cast<QVBoxLayout*>(m_listWrap->layout());
    for (const auto& it : list) 
    {
        auto* row = new InstallRow(it, m_listWrap);
        listLay->addWidget(row);
        m_rows << row;
        connect(row, &InstallRow::InstallClicked, this, &InstallWidget::DisInstall);
    }
    BuildProgressUI();                                                          // 进度条UI
    listLay->addStretch(1);
}

void InstallWidget::paintEvent(QPaintEvent* event)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    QPixmap bg(":/demand/Images/InstallBg.png");                                                                
    if (!bg.isNull())
        p.drawPixmap(rect(), bg);
}

QString InstallWidget::styleSheet()
{
    return R"(
/*** 基础 ***/
#InstallWidget {
    background: #0E0F12;            /* 深灰背景 */
    color: #EDEDED;
    font-size: 14px;
}

QLabel {
    color: #EDEDED;
}

/*** 表头 ***/
#Header { padding: 0px; }
#HeaderText {
    color: #9AA0A6;
}

/*** 分隔线 ***/
#Divider {
    background: rgba(255,255,255,0.08);
    border: none;
}

/*** 行卡片 ***/
#Row {
    background: rgba(255,255,255,0.04);
    border: 1px solid rgba(255,255,255,0.06);
    border-radius: 12px;
}
#Row:hover {
    background: rgba(255,255,255,0.06);
    border-color: rgba(255,255,255,0.12);
}

/*** 名称 ***/
#GameName {
    font-size: 14px;
    font-weight: 400;
}

/*** 图标 ***/
#GameIcon {
    border-radius: 8px;
}
)";
}

#pragma region /* 安装游戏 */

void InstallWidget::BuildProgressUI()
{
    // 进度卡片（替换你现在那段）
    m_installBox = new QFrame(this);
    m_installBox->setObjectName("InstallBox");
    auto* row = new QHBoxLayout(m_installBox);
    row->setContentsMargins(14, 10, 14, 12);
    row->setSpacing(12);

    // 左侧图标
    auto* icon = new QLabel(m_installBox);
    icon->setObjectName("InstallIcon");
    icon->setPixmap(QIcon(":/icons/download.svg").pixmap(20, 20)); // 自己的图标资源
    icon->setFixedSize(22, 22);
    icon->setAlignment(Qt::AlignCenter);

    // 中间标题 + 进度条
    auto* mid = new QVBoxLayout; mid->setSpacing(6);
    m_installStage = new QLabel(u8"准备安装…", m_installBox);
    m_installStage->setObjectName("InstallTitle");
    m_installStage->setTextInteractionFlags(Qt::NoTextInteraction);

    m_installBar = new QProgressBar(m_installBox);
    m_installBar->setObjectName("InstallBar");
    m_installBar->setRange(0, 100);
    m_installBar->setValue(0);
    m_installBar->setTextVisible(false);         // 文案用左侧标题就行，更干净
    m_installBar->setMinimumHeight(14);
    mid->addWidget(m_installStage);
    mid->addWidget(m_installBar);

    // 组装
    row->addWidget(icon);
    row->addLayout(mid, 1);
    m_installBox->setVisible(false);
    m_listWrap->layout()->addWidget(m_installBox);

    // 美化样式（QSS）
    m_installBox->setStyleSheet(R"(
        #InstallBox {
          background: rgba(255,255,255,0.06);
          border: 1px solid rgba(255,255,255,0.10);
          border-radius: 12px;
        }
        #InstallIcon { color: #6bd68c; } /* 如果是字体图标 */
        #InstallTitle {
          color: #E6EDF3;
          font-size: 14px;
          font-weight: 500;
        }
        QProgressBar#InstallBar {
          background: rgba(255,255,255,0.08);
          border: 1px solid rgba(255,255,255,0.12);
          border-radius: 8px;
          padding: 2px;                    /* 让chunk有内边距，圆角更自然 */
        }
        QProgressBar#InstallBar::chunk {
          border-radius: 6px;
          background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                                      stop:0  #2BC866,
                                      stop:1  #7EE28F);
        }
        )");

    // 可选：卡片投影（有层次感）
    auto* shadow = new QGraphicsDropShadowEffect(this);
    shadow->setBlurRadius(18);
    shadow->setColor(QColor(0, 0, 0, 120));
    shadow->setOffset(0, 4);
    m_installBox->setGraphicsEffect(shadow);

    BindSlotToADB();
}

void InstallWidget::BindSlotToADB()
{
    /* 开始安装 */
    connect(ADBTools::Instance().get(), &ADBTools::StartInstall, this, [=](QString apkName)
        {
            m_installBox->setVisible(true);
            m_installBar->setRange(0, 0);
            m_installStage->setText(QString(u8"正在安装 %1：安装中…").arg(apkName));
        }, Qt::QueuedConnection);

    /* 某一个安装包安装完成 */
    connect(ADBTools::Instance().get(), &ADBTools::InstallFinished, this, [=](bool ok, QString apkName)
        {
            m_installBar->setRange(0, 100);
            if (ok)
            {
                m_installBar->setValue(100);
                m_installStage->setText(QString(u8"%1 安装完成").arg(apkName));
            }
            else
            {
                m_installBar->setValue(m_installBar->value());
                m_installStage->setText(QString(u8"%1 安装失败").arg(apkName));
            }
        }, Qt::QueuedConnection);

    /* 所有的安装包安装完成 */
    connect(ADBTools::Instance().get(), &ADBTools::InstallFinishedForAll, this, [=]()
        {
            // 完成安装的修改
            finishInstall();

            // 写入到本地
            QString deviceID = ADBTools::Instance()->GetDeviceID();
            QString deviceNick = UserMgr::Instance()->getUserInfo().UserName +
                QString("_%1").arg(UserMgr::Instance()->getUserInfo().CurrDeviceCount + 1);

            JsonTool::Instance()->AddDevice(deviceID, deviceNick);

            // 添加设备到界面
            bool ret = UserMgr::Instance()->AddUserDevice(deviceID, deviceNick);
            if (ret)
            {
                qDebug() << QString::fromLocal8Bit("添加设备成功!!!") << deviceID << deviceNick;
                DeviceList::Instance()->addDeviceID(deviceID, deviceNick);
                emit SignalSend::Instance()->SigAddDeviceRet(true);
            }

        }, Qt::QueuedConnection);
}

void InstallWidget::DisInstall(const QString& mapSize)
{
    if (m_installing) return;

    m_installing = true;
    for (auto* row : m_rows) row->SetBtnEnabled(false);

    // 检查设备环境
    bool isNormal = ADBTools::Instance()->CheckInstallEnvironment();
    if (!isNormal)
    {
        TipWidget::showTip(this, QString::fromLocal8Bit("安装失败, 请检查头显设备是否正确连接"));
        for (auto* row : m_rows) row->SetBtnEnabled(true);
        m_installing = false;
        return;
    }

    // 0.检查设备数量
    UserInfo userinfo = UserMgr::Instance()->getUserInfo();
    if (userinfo.CurrDeviceCount == userinfo.MaxDeviceCount)
    {
        if (!userinfo.DeviceList.contains(ADBTools::Instance()->GetDeviceID()))
        {
            TipWidget::showTip(this, QString::fromLocal8Bit("设备已满，请删除!"));
        }
    }

    if (userinfo.CurrDeviceCount > userinfo.MaxDeviceCount)
    {
        qDebug() << QString::fromLocal8Bit("设备数量 =  ") << userinfo.CurrDeviceCount;
        TipWidget::showTip(this, QString::fromLocal8Bit("设备已满，请删除!"));
        for (auto* row : m_rows) row->SetBtnEnabled(true);
        m_installing = false;
        return;
    }

    // 检查APK是否存在
    if (!QFile(ClientApkPath).exists() || !QFile(PvPApkPath).exists())
    {
        TipWidget::showTip(this, QString::fromLocal8Bit("APK文件不存在，请检查!"));
        for (auto* row : m_rows) row->SetBtnEnabled(true);
        m_installing = false;
        return;
    }

    // 1.根据设置来修改安卓配置文件
    InstallConfig(mapSize, ClientConfigPath, true);

    // 2.安装windouws配置文件路径

    // 1.根据设置来修改安卓配置文件
    InstallConfig(mapSize, ClientConfigPath, true);

    // 2.安装windouws配置文件路径
    InstallConfig(mapSize, PvPConfigPath, false);

    // 3.安装软件
    QMap<QString, QString> APKS;
    APKS.insert("DemandClient", ClientApkPath);
    APKS.insert(INFINITE_WAR_GAME_NAME, PvPApkPath);

    ADBTools::Instance()->InstallApks(APKS);
}

void InstallWidget::InstallConfig(const QString& mapSize, QString ConfigPath, bool bIsAndorid)
{
    QJsonDocument doc;
    QJsonObject obj;
    JsonTool::Instance()->readJsonFile(ConfigPath, doc);
    obj = doc.object();

    obj[MAP_SIZE] = mapSize;

    if (bIsAndorid)
    {
        // 获取设备ID
        obj["ID"] = ADBTools::Instance()->GetDeviceID();
        obj["Nick"] = UserMgr::Instance()->getUserInfo().UserName + QString("_%1").arg(UserMgr::Instance()->getUserInfo().CurrDeviceCount + 1);

        QJsonDocument newDoc(obj);
        JsonTool::Instance()->writeJsonFile(ConfigPath, newDoc);

        // 2.安装安卓配置文件
        ADBTools::Instance()->PushConfig(ConfigPath, AndroidConfigPath);
    }
    else
    {
        QJsonDocument newDoc(obj);
        JsonTool::Instance()->writeJsonFile(ConfigPath, doc);
    }
}

void InstallWidget::finishInstall()
{
    // 顶部按钮状态 & 提示
    for (auto* row : m_rows) row->SetBtnEnabled(true);

    qDebug() << QString::fromLocal8Bit("安装完成");
    TipWidget::showTip(m_listWrap, QString::fromLocal8Bit("安装完成!"));
    m_installBar->setValue(100);

    // 过一会儿把进度条收起
    QTimer::singleShot(2000, this, [this]
        {
            m_installBox->setVisible(false);
            m_installBar->setRange(0, 100);
            m_installBar->setValue(0);
            m_installStage->setText(u8"");
            m_installing = false;
        });
}

#pragma endregion