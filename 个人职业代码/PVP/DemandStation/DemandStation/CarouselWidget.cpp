#include "CarouselWidget.h"

// ----- 缩略图 -----
ThumbButton::ThumbButton(QWidget* parent) :QAbstractButton(parent)
{
    setCheckable(true);
    setCursor(Qt::PointingHandCursor);
    setFocusPolicy(Qt::StrongFocus);
}

void ThumbButton::paintEvent(QPaintEvent*)
{
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);

    const QRect r = rect();
    const QRect inner = r.adjusted(borderW, borderW, -borderW, -borderW);

    // 圆角裁剪后绘图
    QPainterPath clip; clip.addRoundedRect(inner, radius, radius);
    p.setClipPath(clip);

    // 背景图（等比裁剪铺满）
    if (!img.isNull()) 
    {
        QPixmap scaled = img.scaled(inner.size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);
        QPoint topLeft(inner.center().x() - scaled.width() / 2, inner.center().y() - scaled.height() / 2);
        p.drawPixmap(topLeft, scaled);
    }
    else 
    {
        p.fillRect(inner, QColor(35, 35, 35));
    }

    p.setClipping(false);

    // 悬浮/按下蒙层
    if (isDown())         p.fillRect(inner, QColor(0, 0, 0, 80));
    else if (underMouse()) p.fillRect(inner, QColor(255, 255, 255, 25));

    // 选中描边（紧贴图片，无缝隙）
    if (isChecked() || hasFocus()) {
        QPen pen(QColor(123, 0, 0), borderW);
        p.setPen(pen);
        p.setBrush(Qt::NoBrush);
        p.drawRoundedRect(inner, radius, radius);
    }
}

// ----- 海报 -----
CoverView::CoverView(QWidget* parent) :QWidget(parent) 
{
    resize(864, 500);
    setObjectName("coverView");
}

void CoverView::setPixmap(const QPixmap& pm) { pix = pm; update(); }

void CoverView::paintEvent(QPaintEvent*) 
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform, true);
    p.fillRect(rect(), QColor(12, 12, 12));
    if (!pix.isNull()) 
    {
        QPixmap scaled = pix.scaled(size(), Qt::IgnoreAspectRatio, Qt::SmoothTransformation);
        QPoint topLeft((width() - scaled.width()) / 2, (height() - scaled.height()) / 2);
        p.drawPixmap(topLeft, scaled);
    }
    // 金色描边
    QPen pen(QColor(123, 0, 0), 4);
    p.setPen(pen);
    p.setBrush(Qt::NoBrush);
    p.drawRect(rect().adjusted(2, 2, -2, -2));
}

// ----- Carousel -----
static QString CarouselStyle(R"(
QWidget { background: transparent; }
QToolButton {
  background: rgba(0,0,0,120);
  color: white;
  border: none;
  border-radius: 14px;
  padding: 4px 5px;
}
QToolButton:hover { background: rgba(255,255,255,90); color: black; }
)");

Carousel::Carousel(QWidget* parent) : QWidget(parent)
{
    setStyleSheet(CarouselStyle);

    // 根布局：上（海报）/ 下（缩略）
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(28, 0, 28, 24);                                                               // 保证上下有明确间隔
    root->setSpacing(16);

    // 海报窗口：只包含logo与海报和左右箭头
    poster = new QWidget(this);

    // logo
    logo = new QLabel(poster);
    logo->setPixmap(QPixmap(":/demand/Images/Login/Logo.png"));
    logo->setStyleSheet("background: transparent;");
    logo->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    logo->adjustSize();

    // 海报
    cover = new CoverView(poster);                                                                          // 海报
    cover->move(0, 43);
    left = new QToolButton(cover);
    right = new QToolButton(cover);
    for (QToolButton* b : { left, right }) 
    {
        b->setAutoRaise(true);
        b->setCursor(Qt::PointingHandCursor);
        b->setFixedSize(38, 28);
        b->show();                                                                                          // 作为 overlay 漂浮在 poster 上
    }
    left->setIcon(QIcon(":/demand/Images/Arrow_Left.png"));
    right->setIcon(QIcon(":/demand/Images/Arrow_Right.png"));

    logo->move((864 - logo->width()) / 2, 0);
    left->move(15, cover->height() / 2 - left->height() / 2);
    right->move(cover->width() - right->width() - 15, cover->height() / 2 - right->height() / 2);

    root->addWidget(poster, 1);

    // 2) 缩略图窗口：独立于海报，不用布局，绝对摆放
    thumbBar = new QWidget(this);
    thumbBar->setObjectName("thumbBar");
    thumbBar->setLayout(nullptr);                                                                           // 关键：禁用布局
    thumbBar->setFixedHeight(thumbSize.height() + 40);
    root->addWidget(thumbBar, 0);

    connect(left, &QToolButton::clicked, this, [this] { go(-1); });
    connect(right, &QToolButton::clicked, this, [this] { go(+1); });

    setFocusPolicy(Qt::StrongFocus);
    setLayout(root);
}

void Carousel::setImages(const QStringList& paths) 
{
    images = paths;

    // 清旧缩略
    for (auto* b : buttons) b->deleteLater();
    buttons.clear();

    // 生成缩略（父对象 = thumbBar；不进布局）
    for (int i = 0; i < images.size(); ++i) 
    {
        auto* btn = new ThumbButton(thumbBar);
        btn->setFixedSize(thumbSize);
        btn->setImage(QPixmap(images[i]));
        btn->setCheckable(true);
        btn->show();
        buttons.push_back(btn);
        connect(btn, &QToolButton::clicked, this, [this, i] { setCurrent(i); });
    }

    // 初始布局与选中
    layoutThumbnails();
    if (!buttons.isEmpty()) {
        buttons[2]->setChecked(true);
        setCurrent(2);
    }
}

void Carousel::keyPressEvent(QKeyEvent* e) 
{
    if (e->key() == Qt::Key_Left) { go(-1); e->accept(); return; }
    if (e->key() == Qt::Key_Right) { go(+1); e->accept(); return; }
    QWidget::keyPressEvent(e);
}

void Carousel::setCurrent(int i) {
    if (i < 0 || i >= images.size()) return;
    cur = i;

    // 同步选中态
    for (int k = 0; k < buttons.size(); ++k)
        buttons[k]->setChecked(k == i);

    // 切换海报
    cover->setPixmap(QPixmap(images[i]));
    left->raise(); right->raise(); logo->raise();

    // 缩略层级/透明度
    for (int k = 0; k < buttons.size(); ++k)
        buttons[k]->setWindowOpacity(k == i ? 1.0 : 0.55);
    
    setDefaultCover();
    buttons[i]->raise();

    emit currentChanged(i);
}

void Carousel::go(int step) 
{
    if (images.isEmpty()) return;
    int i = (cur + step + images.size()) % images.size();
    setCurrent(i);
}

void Carousel::layoutThumbnails()
{
    if (!thumbBar) return;
    // 纵向居中
    int top = (thumbBar->height() - thumbSize.height()) / 2;

    int x = 0;
    int y = (thumbBar->height() - thumbSize.height()) / 2;

    // 对这五张图片进行设置位置
    buttons[0]->setGeometry(x, y, thumbSize.width(), thumbSize.height());
    x += (thumbSize.width() - overlapX);
    y += overlapY;
    buttons[1]->setGeometry(x, y, thumbSize.width(), thumbSize.height());
    x += (thumbSize.width() - overlapX);
    y += overlapY;
    buttons[2]->setGeometry(x, y, thumbSize.width(), thumbSize.height());
    x += (thumbSize.width() - overlapX);
    y -= overlapY;
    buttons[3]->setGeometry(x, y, thumbSize.width(), thumbSize.height());
    x += (thumbSize.width() - overlapX);
    y -= overlapY;
    buttons[4]->setGeometry(x, y, thumbSize.width(), thumbSize.height());

    // 设置层级
    setDefaultCover();

    // 视觉层级与透明度
    for (int i = 0; i < buttons.size(); ++i)
        buttons[i]->setWindowOpacity(i == cur ? 1.0 : 0.55);
    if (cur >= 0 && cur < buttons.size())
        buttons[cur]->raise();
}

void Carousel::setDefaultCover()
{
    buttons[0]->raise();
    buttons[1]->raise();
    buttons[4]->raise();
    buttons[3]->raise();
    buttons[2]->raise();
    qDebug() << logo->size() << poster->size() << cover->size() << size();
}