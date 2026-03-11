// herozonewindow.cpp
#include "HeroZoneWindow.h"
#include "TitleBar.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QStackedLayout>
#include <QDebug>
#include <QPainter>
#include <QRandomGenerator>
#include <QListWidget>
#include <QButtonGroup>
#include "SignalSend.h"
#include "GameItem.h"
#include "Macro.h"
#include "GameCenterWidget.h"
#include "GameWidget.h"
#include "SettingWidget.h"


HeroZoneWindow::HeroZoneWindow(QWidget* parent) : QWidget(parent) 
{
    resize(1100, 800);

    setAutoFillBackground(false);
    setAttribute(Qt::WA_OpaquePaintEvent); // 我来负责整窗绘制，更高效

    m_bgCache = QPixmap(":/MiNi/Images/MiNiWorld/HZBg.png");

    // 1.根布局(垂直布局)
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // 2.顶部栏
    m_title = new TitleBar(this);
    m_title->setAutoFillBackground(false);
    m_title->setStyleSheet("background:transparent;");
    root->addWidget(m_title);

    // 3.主窗口(水平布局)
    auto* center = new QWidget(this);
    QHBoxLayout* hbox = new QHBoxLayout(center);
    hbox->setContentsMargins(0, 0, 0, 0);
    hbox->setSpacing(0);

    center->setStyleSheet("background:transparent;");
    center->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    
    // 左侧边栏
    m_gameItems.insert(GAME_CENTER_NAME, ":/MiNi/Images/MiNiWorld/GameCenter.png");
    m_gameItems.insert(MINI_WORLD_GAME_NAME, ":/MiNi/Images/MiNiWorld/Icon.png");
    m_gameItems.insert("Setting", ":/MiNi/Images/MiNiWorld/Setting.png");
    m_leftList_c = new QListWidget(center);
    QVBoxLayout* listLayout = new QVBoxLayout(m_leftList_c);
    listLayout->setContentsMargins(0, 0, 0, 0);
    listLayout->setSpacing(0);
    m_leftList_c->setStyleSheet("QListWidget { background-image: url(:/MiNi/Images/MiNiWorld/List.png); border: none; }");
    m_leftList_c->setFixedWidth(HZ_LIST_WIDTH);

    // 按钮组
    m_leftList_btns = new QButtonGroup(m_leftList_c);
    m_leftList_btns->setExclusive(true);                                                                // 互斥选中

    // 添加游戏Item
    AddGameItem(GAME_CENTER_NAME);
    AddGameItem(MINI_WORLD_GAME_NAME);

    // 添加弹簧把两个标签顶上去
    listLayout->addStretch(1);

    // 添加设置按钮
    AddGameItem("Setting");
    m_leftList_btns->button(0)->setChecked(true);

    hbox->addWidget(m_leftList_c, 0);

    // 右边堆栈窗口
    m_stack = new QStackedLayout(center);
    m_stack->setContentsMargins(0, 0, 0, 0);
    m_stack->setSpacing(0);

    // 游戏中心窗口
    GameCenterWidget* gameCenter = new GameCenterWidget(center);
    m_stack->addWidget(gameCenter);
    m_stack->setCurrentIndex(0);

    // 游戏窗口
    GameWidget* gameWidget = new GameWidget(center);
    m_stack->addWidget(gameWidget);

    // 设置窗口
    SettingWidget* setting = new SettingWidget(center);
    m_stack->addWidget(setting);

    connect(m_leftList_btns, QOverload<int>::of(&QButtonGroup::buttonClicked),
        m_stack, &QStackedLayout::setCurrentIndex);

    hbox->addLayout(m_stack, 1);
    root->addWidget(center, 1);
}

void HeroZoneWindow::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.drawPixmap(rect(), m_bgCache);
}

void HeroZoneWindow::AddGameItem(QString name)
{
    if (m_leftList_btns->buttons().count() < 3)
    {
        GameItem* gameItem = new GameItem(name, m_gameItems.value(name), m_leftList_c);
        gameItem->setCheckable(true);
        gameItem->setChecked(true);
        m_leftList_btns->addButton(gameItem, m_leftList_btns->buttons().count());
        m_leftList_c->layout()->addWidget(gameItem);
    }
}