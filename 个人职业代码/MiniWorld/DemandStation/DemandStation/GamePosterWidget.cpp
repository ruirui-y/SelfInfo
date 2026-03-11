#include "GamePosterWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QDebug>


static QString StyleStr(R"(
/* 按钮 */        
QPushButton 
{
	color: #905900; font-weight: 400; font-size: 20px;
    border: none; border-radius: 10px;
    background-position: center; background-repeat: no-repeat;
}

QPushButton
{
	background-image: url(:/MiNi/Images/MiNiWorld/Login/NormalBtn.png);
}

QPushButton:hover 
{
	background-image: url(:/MiNi/Images/MiNiWorld/Login/HoverBtn.png);
}
QPushButton:pressed 
{
    background-image: url(:/MiNi/Images/MiNiWorld/Login/PressBtn.png);
    margin-top: 2px;                /* 整个按钮向下“压”2px */
    margin-bottom: 0px;
}
)");


GamePosterWidget::GamePosterWidget(QWidget *parent)
	: QWidget(parent)
{
	BuildUI();
}

GamePosterWidget::~GamePosterWidget()
{}

void GamePosterWidget::BuildUI()
{
	resize(920, 660);
	setStyleSheet(StyleStr);
	QVBoxLayout* root = new QVBoxLayout(this);
	root->setContentsMargins(0, 0, 0, 20);
	root->setSpacing(10);

	// 海报界面
	QWidget* poster = new QWidget(this);
	QLabel* posterLabel = new QLabel(poster);
	QPixmap pix(":/MiNi/Images/MiNiWorld/0.png");
	posterLabel->setPixmap(pix.scaled(920, 571, Qt::IgnoreAspectRatio, Qt::SmoothTransformation));
	posterLabel->setScaledContents(true);
	layout()->addWidget(poster);
	poster->setObjectName("poster");

	// 按钮界面
	QWidget* buttonWidget = new QWidget(this);
	QHBoxLayout* buttonLayout = new QHBoxLayout(buttonWidget);
	buttonLayout->setContentsMargins(0, 0, 0, 0);
	buttonLayout->setSpacing(0);
	buttonWidget->setObjectName("buttonWidget");

	// 按钮
	QPushButton* roomBtn = new QPushButton(buttonWidget);
	roomBtn->setObjectName("roomBtn");
	roomBtn->setText(u8"进入房间");
	roomBtn->setFixedSize(200, 60);
	roomBtn->setCursor(Qt::PointingHandCursor);

	connect(roomBtn, &QPushButton::clicked, this, &GamePosterWidget::EnterRoom);

	buttonLayout->addWidget(roomBtn, 0, Qt::AlignCenter);

	root->addWidget(poster, 1);
	root->addWidget(buttonWidget);
}