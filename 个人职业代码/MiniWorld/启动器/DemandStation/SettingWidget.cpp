#include "SettingWidget.h"
#include <QVBoxLayout>
#include <QToolButton>
#include <QStackedWidget>
#include <QButtonGroup>
#include "Macro.h"
#include "RegularWidget.h"


static QString TabStyle(R"(
QToolButton#nameBtn {
	font-size: 20px;
}
QToolButton {
    color: #BBBBBB;
    background: transparent;
    border: none;
    padding: 6px 12px;
    /* 预留2px高度，未选中时看不见，避免切换时布局跳动 */
    border-bottom: 2px solid transparent;
    outline: 0;
}

QToolButton:hover {
    background: rgba(255,255,255,0.06);
    /* 悬浮也不显示下划线 */
    border-bottom-color: transparent;
}

QToolButton:checked {
    color: #FFFFFF;
    border-bottom-color: #FFFFFF;   /* 只有选中有下划线 */
}

QToolButton:pressed {
    background: rgba(255,255,255,0.10);
}
)");

SettingWidget::SettingWidget(QWidget* parent)
	: QWidget(parent)
{
	BuildUI();
}

SettingWidget::~SettingWidget()
{
}

void SettingWidget::BuildUI()
{
	QVBoxLayout* root = new QVBoxLayout(this);
	root->setContentsMargins(0, 0, 0, 0);
	root->setSpacing(0);

	// 1.游戏名称窗口
	QWidget* nameWidget = new QWidget(this);
	QHBoxLayout* nameLayout = new QHBoxLayout(nameWidget);
	nameLayout->setContentsMargins(0, 0, 0, 0);
	nameLayout->setSpacing(0);
	QToolButton* nameBtn = new QToolButton(nameWidget);
	nameBtn->setFixedHeight(40);
	nameBtn->setText(u8"设置");
	nameBtn->setObjectName("nameBtn");
	nameBtn->setCheckable(false);
	nameBtn->setStyleSheet(TabStyle);
	nameLayout->addWidget(nameBtn, Qt::AlignLeft);
	nameLayout->addStretch(1);

	// 2.工具条窗口
	m_tabBarWidget = new QWidget(this);
	QHBoxLayout* tabLayout = new QHBoxLayout(m_tabBarWidget);

	// 工具条
	QToolButton* gamesBtn = new QToolButton(m_tabBarWidget); gamesBtn->setText(u8"常规"); gamesBtn->setCheckable(true); gamesBtn->setStyleSheet(TabStyle);
	QToolButton* deviceBtn = new QToolButton(m_tabBarWidget); deviceBtn->setText(u8"设备"); deviceBtn->setCheckable(true); deviceBtn->setStyleSheet(TabStyle);
	QToolButton* roomBtn = new QToolButton(m_tabBarWidget); roomBtn->setText(u8"PICO"); roomBtn->setCheckable(true); roomBtn->setStyleSheet(TabStyle);
	tabLayout->addWidget(gamesBtn); tabLayout->addWidget(deviceBtn); tabLayout->addWidget(roomBtn);
	for (QToolButton* btn : { nameBtn, gamesBtn, deviceBtn, roomBtn })
		btn->setCursor(Qt::PointingHandCursor);

	QButtonGroup* group = new QButtonGroup(this);
	group->setExclusive(true);
	group->addButton(gamesBtn, 0);
	group->addButton(deviceBtn, 1);
	group->addButton(roomBtn, 2);
	gamesBtn->setChecked(true);															// 初始选中
	tabLayout->addStretch(1);

	// 3.堆栈窗口
	m_stackedWidget = new QStackedWidget(this);

	// 常规窗口
	RegularWidget* regularWidget = new RegularWidget(this);
	m_stackedWidget->addWidget(regularWidget);

	m_stackedWidget->resize(920, 660);
	root->addWidget(nameWidget);
	root->addWidget(m_tabBarWidget);
	root->addWidget(m_stackedWidget, 1);

	connect(group, QOverload<int>::of(&QButtonGroup::buttonClicked),
		m_stackedWidget, &QStackedWidget::setCurrentIndex);
}