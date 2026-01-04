#include "hexspinbox.h"

hexSpinBox::hexSpinBox(QWidget* parent)
    :QSpinBox{parent}
{
    setRange(0, 255);
    validator = new QRegExpValidator(QRegExp("[0-9a-fA-F]{1,8}"), this); // 0x00 0xFF

}

QValidator::State hexSpinBox::validate(QString &text, int& pos) const
{
    return validator->validate(text, pos);
}

int hexSpinBox::valueFromText(const QString& text) const
{
    return text.toInt(nullptr, 16);
}

QString hexSpinBox::textFromValue(int value) const
{
    return QString::number(value, 16).toUpper();
}

