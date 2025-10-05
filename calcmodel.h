#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>

#include <memory>

class ICalcCore;

class CalcModel : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString display READ display NOTIFY displayChanged)

public:
    explicit CalcModel(std::unique_ptr<ICalcCore> core,
                           QObject* parent = nullptr);

    QString display() const;
    Q_INVOKABLE void press(int buttonValue);

signals:
    void displayChanged();

private:
    void updateDisplay();

private:
    std::unique_ptr<ICalcCore> _core;
    QString _display;
};
