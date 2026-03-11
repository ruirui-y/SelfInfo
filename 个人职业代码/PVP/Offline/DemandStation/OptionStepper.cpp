#include "OptionStepper.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>
#include <QHBoxLayout>
#include <QToolButton>
#include <QKeyEvent>


OptionStepper::OptionStepper(const QString& title,
	const QStringList& options,
	QWidget* parent)
	: QWidget(parent), m_options(options) 
{
	// 根布局(垂直布局) + 标题 + 选择窗口(水平布局)
	auto* root = new QVBoxLayout(this);
	root->setContentsMargins(0, 0, 0, 0);
	root->setSpacing(8);

	// 标题
	m_title = new QLabel(title, this);
	m_title->setObjectName("title");

	// 选择窗口
	auto* pill = new QFrame(this);
	pill->setObjectName("pill");
	pill->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
	pill->setFixedHeight(48);

	auto* h = new QHBoxLayout(pill);
	h->setContentsMargins(8, 6, 8, 6);
	h->setSpacing(4);

	// 左右按钮
	m_left = new QToolButton(pill);
	m_right = new QToolButton(pill);
	for (auto* b : { m_left, m_right }) 
	{
		b->setObjectName("chev");
		b->setAutoRaise(true);
		b->setCursor(Qt::PointingHandCursor);
		b->setFocusPolicy(Qt::StrongFocus);
		b->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
		b->setMinimumWidth(40);
	}
	m_left->setText(QString::fromUtf8("<")); 
	m_right->setText(QString::fromUtf8(">"));

	// 选择值
	m_value = new QLabel(this);
	m_value->setObjectName("value");
	m_value->setAlignment(Qt::AlignCenter);

	h->addWidget(m_left);
	h->addWidget(m_value, 1);
	h->addWidget(m_right);

	root->addWidget(m_title);
	root->addWidget(pill);

	setCurrentIndex(0);

	QObject::connect(m_left, &QToolButton::clicked, this, &OptionStepper::stepLeft);
	QObject::connect(m_right, &QToolButton::clicked, this, &OptionStepper::stepRight);
}

void OptionStepper::setOptions(const QStringList& options) 
{
	m_options = options;
	if (m_index >= m_options.size()) m_index = 0;
	updateText();
}

int OptionStepper::currentIndex() const { return m_index; }
QString OptionStepper::currentText() const { return m_options.value(m_index); }

void OptionStepper::setCurrentIndex(int i) 
{
	if (m_options.isEmpty()) return;
	m_index = (i % m_options.size() + m_options.size()) % m_options.size();
	updateText();
	emit valueChanged(currentText());
}

void OptionStepper::keyPressEvent(QKeyEvent* e) 
{
	if (e->key() == Qt::Key_Left) { stepLeft(); return; }
	if (e->key() == Qt::Key_Right) { stepRight(); return; }
	QWidget::keyPressEvent(e);
}

void OptionStepper::stepLeft() { setCurrentIndex(m_index - 1); }
void OptionStepper::stepRight() { setCurrentIndex(m_index + 1); }

void OptionStepper::updateText() { m_value->setText(m_options.value(m_index)); }