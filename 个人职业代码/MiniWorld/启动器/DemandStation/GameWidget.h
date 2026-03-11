#ifndef GAMEWIDGET_H
#define GAMEWIDGET_H

#include <QWidget>

class QStackedWidget;

class GameWidget  : public QWidget
{
	Q_OBJECT

public:
	GameWidget(QWidget *parent);
	~GameWidget();

private:
	void BuildUI();

private:
	QWidget* m_tabBarWidget = nullptr;
	QStackedWidget* m_stackedWidget = nullptr;
};

#endif // GAMEWIDGET_H
