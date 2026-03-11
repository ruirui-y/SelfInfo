#ifndef INSTALL_WIDGET_H
#define INSTALL_WIDGET_H
#include <QWidget>
#include <QVector>
#include "installrow.h"

class InstallWidget : public QWidget
{
    Q_OBJECT
public:
    explicit InstallWidget(QWidget* parent = nullptr);
    static QString styleSheet();                                                    // 深色主题样式

private:
    void BindSlotToADB();
    void buildHeader(QWidget* parent);
    void BuildProgressUI();                                                         // 构建进度条UI
    void populate();
    void InstallConfig(const QString& mapSize, QString ConfigPath, bool bIsAndorid);

protected:
    void paintEvent(QPaintEvent* event) override;

private slots:
    void DisInstall(const QString& mapSize);
    void finishInstall();                                                           // 安装完成   

private:
    QWidget* m_listWrap = nullptr;                                                  // 滚动区域里的内容面板
    QVector<InstallRow*> m_rows;
    QVBoxLayout* root = nullptr;                                                    // 根布局

    // 进度UI
    QWidget* m_installBox = nullptr;                                                // 一整行容器（点击安装时才显示）
    QLabel* m_installStage = nullptr;                                               // 提示“正在安装 XX：上传/安装中…”
    QProgressBar* m_installBar = nullptr;                                           // 进度条
    bool          m_installing = false;                                             // 防连点
};

#endif