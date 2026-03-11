#include "mainWindow.h"
#include "DemandServer.h"

mainWindow::mainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    // Æô¶¯¼àÌý
    DemandServer::Instance()->StartListening();
    setWindowTitle("MiniWorld3.0");
}

mainWindow::~mainWindow()
{}