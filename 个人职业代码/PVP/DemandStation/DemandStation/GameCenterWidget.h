#ifndef GAMECENTERWIDGET_H
#define GAMECENTERWIDGET_H

#include <QWidget>
#include "Struct.h"

class QStackedWidget;

class GameCenterWidget  : public QWidget
{
	Q_OBJECT

public:
	GameCenterWidget(QWidget* parent = 0);
	~GameCenterWidget();
	virtual void resizeEvent(QResizeEvent* event);

public:
	void BuildUI();

private:

};

#endif // GAMECENTERWIDGET_H