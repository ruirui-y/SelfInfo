#ifndef ROOM_WIDGET_H
#define ROOM_WIDGET_H

#include <QWidget>

class DeviceListWidget;
class QLabel;

class RoomWidget : public QWidget 
{
    Q_OBJECT
public:
    explicit RoomWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent*) override;

private:
    void UpdateTitle();

private slots:
    void StartGame();

private:
    QLabel* title = nullptr;
    QString m_gameName;                                                                     // ÓÎÏ·Ãû³Æ
    DeviceListWidget* m_deviceList = nullptr;
};

#endif // ROOM_WIDGET_H