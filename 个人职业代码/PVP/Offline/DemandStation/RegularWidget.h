#ifndef REGULARWIDGET_H
#define REGULARWIDGET_H
#include <QWidget>
class OptionStepper;

class RegularWidget  : public QWidget
{
	Q_OBJECT

public:
	RegularWidget(QWidget *parent = 0);
	~RegularWidget();

protected:
	virtual void paintEvent(QPaintEvent* event);

private:
	void applyStyle();
	OptionStepper* m_display = nullptr;
};

#endif // REGULARWIDGET_H