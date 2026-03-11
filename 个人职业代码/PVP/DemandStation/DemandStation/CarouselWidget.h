#ifndef CAROUSELWIDGET_H
#define CAROUSELWIDGET_H

#include <QtWidgets>
#include "Struct.h"

/* 缩略图 */
class ThumbButton : public QAbstractButton {
    Q_OBJECT
public:
    explicit ThumbButton(QWidget* parent = nullptr);

protected:
    virtual void paintEvent(QPaintEvent*) override;

public:
    void setImage(QPixmap pm) { img = pm.scaled(size(), Qt::KeepAspectRatio, Qt::SmoothTransformation); update(); }
    void setCornerRadius(int r) { radius = r; update(); }
    void setBorderWidth(int w) { borderW = w; update(); }

private:
    QPixmap img;
    int radius = 8;
    int borderW = 2;
};

/* 海报 */
class CoverView : public QWidget 
{
    Q_OBJECT
public:
    explicit CoverView(QWidget* parent = nullptr);
    void setPixmap(const QPixmap& pm);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    QPixmap pix;
};

class Carousel : public QWidget 
{
    Q_OBJECT
public:
    explicit Carousel(QWidget* parent = nullptr);
    void setImages(const QStringList& paths);                               // 传入图片路径列表

signals:
    void currentChanged(int index);

protected:
    void keyPressEvent(QKeyEvent* e) override;

private slots:
    void setCurrent(int i);
    void go(int step);

private:
    void layoutThumbnails();
    void setDefaultCover();                                                 // 设置默认层级

private:
    QStringList images;
    int cur = -1;

    QWidget* poster = nullptr;                                              // 海报容器
    QLabel* logo = nullptr;                                                 // logo
    CoverView* cover = nullptr;                                             // 海报
    QToolButton* left = nullptr, * right = nullptr;

    QWidget* thumbBar = nullptr;                                            // 缩略容器（无布局，绝对定位）

    QVector<ThumbButton*> buttons;

    QSize thumbSize = QSize(200, 120);                                      // 缩略尺寸
    int overlapX = 40;                                                      // 缩略横向重叠量
    int overlapY = 10;                                                      // 缩略纵向重叠量
};

#endif // CAROUSELWIDGET_H