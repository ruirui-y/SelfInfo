#ifndef DEVICE_ROW_WIDGET_H
#define DEVICE_ROW_WIDGET_H
#include <QWidget>
#include <functional>
#include "Struct.h"

class QCheckBox;
class QLineEdit;
class QFrame;
class QLabel;
class QTimeEdit;
class QTimer;
class QToolButton;
class QComboBox;
class BaseLineEdit;

/* 列表行控件 */
class DeviceRowWidget : public QWidget 
{
    Q_OBJECT

public:
    explicit DeviceRowWidget(QWidget* parent = nullptr);
    void setInfo(const DeviceInfo& info);
    DeviceInfo info() const;

    // 设置设置在线状态
    void setOnline(bool online);                                                        // 新增：单独设在线
    bool isOnline() const { return m_online; }

    void startTiming();                                                                 // 开始新一轮计时（清零并启动）
    void pauseTiming();                                                                 // 暂停
    void resetTiming();                                                                 // 清零并停止
    qint64 getGameTotalTime() const { return m_elapsedSec; }                            // 获取游戏累计时间

signals:
    void toggled(QString deviceId, bool on);
    void editFinished(std::function<void(QString)> callback);
    void SigRemoveDeviceRequest(QString deviceID);                                      // 移除设备请求

protected:
    /*void mousePressEvent(QMouseEvent* event) override;*/

private:
    void BuildUI();
    void InitIconBtn();                                                                 // 初始化头显头像
    void InitCheckBox();                                                                // 初始化选中框
    void InitOnlineStateLight();                                                        // 初始化在线状态灯
    void InitNameEdit();                                                                // 初始化名称编辑框
    void InitGameTimeEdit();                                                            // 初始化游戏开始累计时间框
    void InitClearTimeBtn();                                                            // 初始化清除时间按钮
    void InitRemoveDeviceBtn();                                                         // 初始化删除设备按钮
    void InitTeamComboBox();                                                            // 初始化队伍选择框
    void InitPlayTimeEdit();                                                            // 初始化游戏时长编辑框

private:
    QString   m_id;                                                                     // 设备ID
    QToolButton* m_deviceIcon = nullptr;                                                // 设备图标
    bool       m_online = false;
    bool m_isInstalled = true;
    QCheckBox* m_cb = nullptr;
    QFrame* m_lamp = nullptr;                                                           // 设备在线状态
    BaseLineEdit* m_name = nullptr;                                                     // 昵称编辑框
    BaseLineEdit* m_playTimeEdit = nullptr;                                             // 游戏时长编辑框
    QComboBox* m_teamComboBox = nullptr;                                                // 队伍选择框
    QTimeEdit* m_gameTimeEdit = nullptr;                                                // 游戏累积进行了多久
    QTimer* m_gameTimer = nullptr;                                                      // 1s 计时器
    qint64 m_elapsedSec = 0;                                                            // 累计秒数
    QToolButton* m_clearTimeBtn = nullptr;                                              // 清除时间按钮
    QToolButton* m_removeDeviceBtn = nullptr;                                           // 删除设备按钮
};

#endif // DEVICE_ROW_WIDGET_H