#ifndef GAMEPOSTERWIDGET_H
#define GAMEPOSTERWIDGET_H

#include <QWidget>

class GamePosterWidget  : public QWidget
{
	Q_OBJECT

public:
	GamePosterWidget(QWidget *parent);
	~GamePosterWidget();

signals:
	void EnterRoom();																	// 进入房间

private:
	void BuildUI();
};

#endif // GAMEPOSTERWIDGET_H