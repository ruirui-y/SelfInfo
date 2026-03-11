#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QtWidgets/QMainWindow>
#include <QThread>
#include "ui_mainWindow.h"

class LoginWidget;
class HeroZoneWindow;
class QStackedWidget;
class ThreadPool;

class mainWindow : public QMainWindow
{
    Q_OBJECT

public:
    mainWindow(QWidget *parent = nullptr);
    ~mainWindow();

    void BindSlots();
    void StartBroadCast();
    void StopBroadCast();

protected:
    virtual void mousePressEvent(QMouseEvent* event) override;

private slots:
    void SlotSwitchToHeroZoneWidget();
    void SlotSwitchToLoginWidget();
    void CloseWidget();

private:
    void SetFrameless(bool on);
    void InitThreadPool();
    void MoveTcpToThread();
    void LoadDevicesData();

private:
    Ui::mainWindowClass ui;
    QStackedWidget* m_pages = nullptr;
    LoginWidget* _LoginWidget = nullptr;
    HeroZoneWindow* _HeroZone = nullptr;
    QThread* th;
    class UDPBroadCaster* worker;
    ThreadPool* threadPool;
};

#endif // MAINWINDOW_H