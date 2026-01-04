#ifndef HEXSPINBOX_H
#define HEXSPINBOX_H

#include <QSpinBox>

class hexSpinBox : public QSpinBox
{
public:
    hexSpinBox(QWidget* parent = nullptr);

protected:
    // 重写三个重要的方法
    QValidator::State validate(QString& text, int& pos) const override;
    int valueFromText(const QString& text) const override;
    QString textFromValue(int value) const override;

private:
    QRegExpValidator* validator;

};

#endif // HEXSPINBOX_H


