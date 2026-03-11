#ifndef SETTINGWIDGET_H
#define SETTINGWIDGET_H

#include <QWidget>

class QStackedWidget;

class SettingWidget : public QWidget
{
	Q_OBJECT

public:
	SettingWidget(QWidget* parent = 0);
	~SettingWidget();

private:
	void BuildUI();

private:
	QWidget* m_tabBarWidget = nullptr;
	QStackedWidget* m_stackedWidget = nullptr;
};

#endif // SETTINGWIDGET_H