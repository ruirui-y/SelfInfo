#include "mainWindow.h"
#include <QtWidgets/QApplication>
#include <QFile>
#include <QDebug>
#include <QDir>
#include <QThread>
#include "ADBTools.h"
#include "UDPBroadCaster.h"
#include "Global.h"
#include "Macro.h"
#include "GameItem.h"
#include "LogRecord.h"
#include <QVBoxLayout>


void LoadStyle(QApplication* app)
{
    QFile file(":/StyleSheet/stylesheet.qss");
    if (file.open(QFile::ReadOnly))
    {
        QString style = QLatin1String(file.readAll());
        app->setStyleSheet(style);
        file.close();
        qDebug() << "Load Style Success";
    }
    else
    {
        qDebug() << "Load Style Failed";
    }
}

// 启动UDP广播
void StartUdpBroad(QApplication &a)
{
    QThread* th = new QThread;
    UDPBroadCaster* worker = new UDPBroadCaster;
    worker->moveToThread(th);

    QObject::connect(th, &QThread::started, worker, &UDPBroadCaster::Start);
    QObject::connect(&a, &QCoreApplication::aboutToQuit, [=]
        {
            th->quit();
            th->wait();
            worker->deleteLater();
            th->deleteLater();
        });

    th->start();
}

void RegisterMetaTypes()
{
    qRegisterMetaType<DeviceInfo>("DeviceInfo");
    qRegisterMetaType<QVector<DeviceInfo>>("QVector<DeviceInfo>");

    qRegisterMetaType<DeviceView>("DeviceView");
    qRegisterMetaType<QVector<DeviceView>>("QVector<DeviceView>");

    qRegisterMetaType<ReqID_TCP>("ReqID_TCP");
}

int main(int argc, char *argv[])
{
    RegisterMetaTypes();
    QString FileName = QString("Log_Offline.txt");
    LogRecord::startRecord(FileName);

    QApplication app(argc, argv);
    mainWindow window;

    // 退出前卸载日志
    QObject::connect(&app, &QCoreApplication::aboutToQuit, []() {
        LogRecord::ShutdownLog();
        });

    app.setWindowIcon(QIcon(":/demand/Images/Demand.ico"));

    // 加载样式表
    LoadStyle(&app);

    return app.exec();
}