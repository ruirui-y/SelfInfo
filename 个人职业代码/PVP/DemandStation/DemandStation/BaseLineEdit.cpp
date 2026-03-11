#include "BaseLineEdit.h"
#include "SignalSend.h"

BaseLineEdit::BaseLineEdit(LETpye type, QString placeholderText, QWidget* parent)
	: _type(type), _placeholderText(placeholderText), _isEditing(false), QLineEdit(parent)
{
	setPlaceholderText(placeholderText);
	setStyleSheet(R"(
        QLineEdit { border:1px solid rgba(255,255,255,55); border-radius:6px; padding:4px 8px; color: #EAF0F6; font-weight:bold; }
        QLineEdit:focus { border:1px solid #10A4FF; }
	)");
	connect(SignalSend::Instance().get(), &SignalSend::SigMouseClickedFromMainWindow, this, &BaseLineEdit::SlotMousePressEvent);

	connect(this, &QLineEdit::textEdited, this, &BaseLineEdit::OnEditStart);
	connect(this, &QLineEdit::editingFinished, this, &BaseLineEdit::OnEditFinish);
	connect(this, &QLineEdit::returnPressed, this, &BaseLineEdit::OnEditFinish);
}

BaseLineEdit::~BaseLineEdit()
{}

void BaseLineEdit::SlotMousePressEvent(QPoint pos)
{
	// 获取当前区域的绝对坐标
	QRect rect = this->geometry();
	// 如果不在区域内，则清除焦点
	if (!rect.contains(pos))
	{
		this->clearFocus();
		return;
	}
}

void BaseLineEdit::OnEditFinish()
{
	clearFocus();

	if (isModified())
	{
		QSignalBlocker blocker(this);
		setText(text().trimmed());
		setModified(false);
	}

	_isEditing = false;

	// 名称
	if (_type == LETpye::LE_Nick)
	{
		emit SigEditFinish([this](QString id) {
			emit SignalSend::Instance()->SigNotifyDeviceRename(id, text().trimmed());
			});
	}
	// 时间
	else if (_type == LETpye::LE_PlayTime)
	{
		emit SigEditFinish([this](QString id) {
			emit SignalSend::Instance()->SigNotifyDevicePlayTime(id, text().trimmed());
			});
	}
}

void BaseLineEdit::OnEditStart()
{
	_isEditing = true;
}