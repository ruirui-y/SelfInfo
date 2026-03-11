#include "InstallRow.h"
#include <QFileInfo>
#include <QStyleOption>
#include <QPainterPath>
#include <QLineEdit>
#include <QJsonObject>
#include <QJsonDocument>
#include <QProgressBar>
#include <QGraphicsDropShadowEffect>
#include "Macro.h"
#include "ADBTools.h"
#include "Global.h"
#include "JsonTool.h"
#include "TipWidget.h"
#include "UserMgr.h"
#include "TCPMgr.h"

static QString StyleStr(R"(
        QPushButton 
		{
			color: #905900; font-weight: 400; font-size: 12px;
            border: none; border-radius: 10px;
            background-position: center; background-repeat: no-repeat;
        }

        QPushButton#InstallBtn
        {
            background-image: url(:/MiNi/Images/MiNiWorld/Install.png);
        }

		QPushButton:hover 
		{
			background-image: url(:/MiNi/Images/MiNiWorld/Login/HoverBtn.png);
		}
		QPushButton:pressed 
		{
		    background-image: url(:/MiNi/Images/MiNiWorld/Login/PressBtn.png);
		    margin-top: 2px;                /* 整个按钮向下“压”2px */
		    margin-bottom: 0px;
		}
)");

InstallRow::InstallRow(const GameItemData& data, QWidget* parent)
    : QWidget(parent), m_data(data)
{
    BuildUI();
}

void InstallRow::BuildUI()
{
    setObjectName("Row");
    setAttribute(Qt::WA_StyledBackground, true);
    setFixedHeight(74);

    // 水平布局
    auto* lay = new QHBoxLayout(this);
    lay->setContentsMargins(16, 10, 16, 10);
    lay->setSpacing(12);

    // 游戏图标
    m_icon = new QLabel(this);
    m_icon->setFixedSize(40, 40);
    m_icon->setObjectName("GameIcon");
    QPixmap iconPm;
    if (!m_data.iconPath.isEmpty() && QFileInfo::exists(m_data.iconPath))
        iconPm = QPixmap(m_data.iconPath);
    m_icon->setPixmap(roundedPixmap(iconPm, 8).scaled(m_icon->size(), Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));

    // 名称（左侧一组：图标 + 名称）
    m_gameName = new QLabel(m_data.name, this);
    m_gameName->setObjectName("GameName");
    m_gameName->setWordWrap(false);
    m_gameName->setMinimumWidth(320);
    m_gameName->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    auto* leftWrap = new QWidget(this);
    auto* leftLay = new QHBoxLayout(leftWrap);
    leftLay->setContentsMargins(0, 0, 0, 0);
    leftLay->setSpacing(12);
    leftLay->addWidget(m_icon);
    leftLay->addWidget(m_gameName, 1);

    // 版本
    m_version = new QLabel(m_data.version, this);
    m_version->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    m_version->setMinimumWidth(90);

    // 地图大小
    m_map = new QLabel(m_data.mapSize, this);
    m_map->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
    m_map->setMinimumWidth(90);

    // 按钮
    m_btn = new QPushButton(this);
    m_btn->setCursor(Qt::PointingHandCursor);
    m_btn->setFixedSize(QSize(100, 40));
    m_btn->setObjectName("InstallBtn");
    m_btn->setText(tr(u8"安装"));
    m_btn->setStyleSheet(StyleStr);
    connect(m_btn, &QPushButton::clicked, this, [this]()
        {
            emit InstallClicked(m_data.mapSize);
        });

    // 布局：列式
    lay->addWidget(leftWrap, 2);
    lay->addWidget(m_version, 0);
    lay->addSpacing(100);
    lay->addWidget(m_map, 0);
    lay->addStretch(1);
    lay->addWidget(m_btn, 0, Qt::AlignRight);
}



QPixmap InstallRow::roundedPixmap(const QPixmap& src, int radius)
{
    QPixmap out(src.size());
    out.fill(Qt::transparent);

    QPainter p(&out);
    p.setRenderHint(QPainter::Antialiasing, true);
    QPainterPath path;
    path.addRoundedRect(src.rect(), radius, radius);
    p.setClipPath(path);
    p.drawPixmap(0, 0, src);
    p.end();
    return out;
}