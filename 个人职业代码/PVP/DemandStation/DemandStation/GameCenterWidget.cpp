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
	":/demand/Images/2.png",
	":/demand/Images/1.png",
	":/demand/Images/0.png",
	":/demand/Images/3.png",
	":/demand/Images/4.png"
	}; 

	Carousel* carousel = new Carousel(this);
	carousel->setImages(m_gameItemList);
	layout->addWidget(carousel);
}