// herozonewindow.h
#ifndef HEROZONEWINDOW_H
#define HEROZONEWINDOW_H

#include <QWidget>
#include <QPaintEvent>

class QStackedLayout; 
class TitleBar; 
class HomePage; 
class SettingsView;
class GameDetailPage;
class QListWidget;
class QButtonGroup;

class HeroZoneWindow : public QWidget 
{
    Q_OBJECT
public:
    explicit HeroZoneWindow(QWidget* parent = nullptr);

public:
    TitleBar* GetTitle() { return m_title; }

protected:
    void paintEvent(QPaintEvent*) override;

private:
    void AddGameItem(QString name);                                                             // ÃÌº””Œœ∑Item

private:
    TitleBar* m_title = nullptr;                                                                // ±ÍÃ‚¿∏
    QStackedLayout* m_stack = nullptr;                                                          // “≥√Ê∂—’ª
    QPixmap m_bgCache;

    QListWidget* m_leftList_c = nullptr;                                                        // ≤‡±ﬂ¿∏
    QButtonGroup* m_leftList_btns = nullptr;                                                    // ≤‡±ﬂ¿∏∞¥≈•◊È
    QMap<QString, QString> m_gameItems;                                                         // ”Œœ∑Item
};

#endif // HEROZONEWINDOW_H