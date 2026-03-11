#include "GameCenterWidget.h"
#include <QVBoxLayout>
#include <QDebug>
#include <QTimer>
#include "CarouselWidget.h"

GameCenterWidget::GameCenterWidget(QWidget *parent)
	: QWidget(parent)
{
	BuildUI();
}

GameCenterWidget::~GameCenterWidget()
{}

void GameCenterWidget::resizeEvent(QResizeEvent* event)
{
	qDebug() << "GameCenterWidget::resizeEvent size() = " << size();
	//setStyleSheet("QWidget{background: green;}");
	//BuildUI();
}

void GameCenterWidget::BuildUI()
{
	QVBoxLayout* layout = new QVBoxLayout(this);
	layout->setContentsMargins(0, 0, 0, 0);
	layout->setSpacing(0);
	// 游戏展示窗口
	QStringList m_gameItemList = {
	":/MiNi/Images/MiNiWorld/2.png",
	":/MiNi/Images/MiNiWorld/1.png",
	":/MiNi/Images/MiNiWorld/0.png",
	":/MiNi/Images/MiNiWorld/3.png",
	":/MiNi/Images/MiNiWorld/4.png"
	}; 

	Carousel* carousel = new Carousel(this);
	carousel->setImages(m_gameItemList);
	layout->addWidget(carousel);
}