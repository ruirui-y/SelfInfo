#include "RegularWidget.h"
#include <QVBoxLayout>
#include <QDebug>
#include <QPaintEvent>
#include <QPainter>
#include <QPixmap>
#include "OptionStepper.h"

void RegularWidget::applyStyle()
{
	QString qss = R"(
		QWidget#page {
		background: qlineargradient(x1:0,y1:0,x2:0,y2:1, stop:0 #111213, stop:1 #0c0d0e);
		color: #EDEDED; font-family: "Microsoft YaHei", "Segoe UI", "Helvetica";
		}
		QLabel#title { font-size: 15px; color: #FFFFFF; background: transparent;}
		QFrame#pill { background: rgba(255,255,255,0.06);
		border: 1px solid rgba(255,255,255,0.08); border-radius: 10px; }
		QLabel#value { font-size: 14px; font-weight: 400; color: #FFFFFF;}
		QToolButton#chev { border: none; background: transparent; font-size: 20px; color: #EDEDED;
		border-radius: 8px; padding: 0px; margin: 0px; }
		QToolButton#chev:hover { background: rgba(255,255,255,0.10); }
		QToolButton#chev:pressed{ background: rgba(255,255,255,0.16); }
)";
	setStyleSheet(qss);
}

RegularWidget::RegularWidget(QWidget *parent)
	: QWidget(parent)
{
	setObjectName("page");

	auto* root = new QVBoxLayout(this);
	root->setContentsMargins(32, 28, 32, 28);
	root->setSpacing(28);

	m_display = new OptionStepper(tr(u8"默认显示"),
		{ u8"显示1：1280*720", u8"显示2：1920*1080" }, this);

	root->addWidget(m_display);
	root->addStretch(1);

	QObject::connect(m_display, &OptionStepper::valueChanged, this,
		[](const QString& t) { qDebug() << "display =>" << t; });

	applyStyle();
}

RegularWidget::~RegularWidget()
{}

void RegularWidget::paintEvent(QPaintEvent* event)
{
	QPainter p(this);
	p.setRenderHint(QPainter::SmoothPixmapTransform, true);
	QPixmap bg(":/MiNi/Images/MiNiWorld/InstallBg.png");                                                                 
	if (!bg.isNull())
		p.drawPixmap(rect(), bg);
}