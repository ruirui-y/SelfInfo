#ifndef BASELINEEDIT_H
#define BASELINEEDIT_H

#include <QLineEdit>
#include <functional>
#include "Enum.h"

class BaseLineEdit  : public QLineEdit
{
	Q_OBJECT

public:
	BaseLineEdit(LETpye type, QString placeholderText, QWidget* parent = 0);
	~BaseLineEdit();

	bool isEditing() const { return _isEditing; }										// 是否正在编辑

signals:
	void SigEditFinish(std::function<void(QString)> callback);							// 编辑完成信号

public slots:
	void SlotMousePressEvent(QPoint pos);
	void OnEditFinish();																// 当编辑完成时
	void OnEditStart();																	// 当编辑开始时

private:
	LETpye _type;
	QString _placeholderText;
	bool _isEditing;
};

#endif // BASELINEEDIT_H