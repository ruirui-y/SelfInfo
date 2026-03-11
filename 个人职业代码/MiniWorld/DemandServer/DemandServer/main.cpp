#include "mainWindow.h"
#include <QtWidgets/QApplication>
#include "LogRecord.h"
#include "PraseJson.h"
#include "Enum.h"
#include "MysqlMgr.h"
#include "SqlExec.h"
#include <QDebug>
#include <QThread>

void RegisterMetaTypes()
{
    qRegisterMetaType<QueryCallback>("QueryCallback");
    qRegisterMetaType<UpdateCallback>("UpdateCallback");
    qRegisterMetaType<ReqID_TCP>("ReqID_TCP");
    qRegisterMetaType<time_t>("time_t");
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    RegisterMetaTypes();

    // 开始记录日志
    LogRecord::startRecord("Log.txt");

    mainWindow window;
    window.show();
    return app.exec();
}