#ifndef OPTION_STEPPED_H
#define OPTION_STEPPED_H

#include <QWidget>
class QLabel;
class QToolButton;

class OptionStepper final : public QWidget 
{
	Q_OBJECT
public:
	explicit OptionStepper(const QString& title,
		const QStringList& options,
		QWidget* parent = nullptr);

	void setOptions(const QStringList& options);
	int currentIndex() const;
	QString currentText() const;

public slots:
	void setCurrentIndex(int i);

signals:
	void valueChanged(const QString& text);

protected:
	void keyPressEvent(QKeyEvent* e) override;

private slots:
	void stepLeft();
	void stepRight();

private:
	void updateText();

private:
	QLabel* m_title = nullptr;
	QLabel* m_value = nullptr;
	QToolButton* m_left = nullptr;
	QToolButton* m_right = nullptr;
	QStringList m_options;
	int m_index = 0;
};

#endif // OPTION_STEPPED_H