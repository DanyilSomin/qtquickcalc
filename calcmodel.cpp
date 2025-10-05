#include "calcmodel.h"

#include "icalccore.h"

CalcModel::CalcModel(std::unique_ptr<ICalcCore> core, QObject *parent)
    : _core{ std::move(core) }, QObject{ parent } {}

QString CalcModel::display() const
{
    return _display;
}

void CalcModel::press(int buttonValue)
{
    if (!_core)
        return;

    auto b = static_cast<CalcButtons>(buttonValue);
    _core->pushButton(b);

    updateDisplay();
}

void CalcModel::updateDisplay()
{
    _display = _core ? QString::fromStdString(_core->display())
                       : QStringLiteral("0");

    emit displayChanged();
}
