#ifndef INSTALLROW_H
#define INSTALLROW_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QHBoxLayout>
#include <QPainter>
class QProgressBar;

struct GameItemData
{
    QString iconPath;                           // 图标（可为空）
    QString name;                               // 游戏名称
    QString version;                            // 版本号
    QString mapSize;                            // 地图尺寸（如：6m*9m）
};

class InstallRow : public QWidget
{
    Q_OBJECT
public:
    explicit InstallRow(const GameItemData& data, QWidget* parent = nullptr);
    void SetBtnEnabled(bool enabled) { m_btn->setEnabled(enabled); }

private:
    static QPixmap roundedPixmap(const QPixmap& src, int radius);
    void BuildUI();

signals:
    void InstallClicked(const QString& mapSize);

private:
    GameItemData m_data;
    QLabel* m_icon = nullptr;
    QLabel* m_gameName = nullptr;
    QLabel* m_version = nullptr;
    QLabel* m_map = nullptr;
    QPushButton* m_btn = nullptr;
};

#endif // INSTALLROW_H