#include "calcpanelmodel.h"

CalcButtonModel::CalcButtonModel(QObject* parent)
    : QAbstractListModel{ parent }
{
    _buttons = {
        { "AC", CalcButtons::AC },       { "␡", CalcButtons::Delete },
        { "%",  CalcButtons::Percent },  { "÷", CalcButtons::Divide },
        { "7",  CalcButtons::Digit7 },   { "8",  CalcButtons::Digit8 },
        { "9",  CalcButtons::Digit9 },   { "×",  CalcButtons::Multiply },
        { "4",  CalcButtons::Digit4 },   { "5",  CalcButtons::Digit5 },
        { "6",  CalcButtons::Digit6 },   { "−",  CalcButtons::Minus },
        { "1",  CalcButtons::Digit1 },   { "2",  CalcButtons::Digit2 },
        { "3",  CalcButtons::Digit3 },   { "+",  CalcButtons::Plus },
        { "±",  CalcButtons::Negate },   { "0",  CalcButtons::Digit0 },
        { ".",  CalcButtons::Dot },      { "=",  CalcButtons::Equal}
    };
}

int CalcButtonModel::rowCount(const QModelIndex& parent) const
{
    return parent.isValid() ? 0 : _buttons.size();
}

QVariant CalcButtonModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid() || index.row() >= _buttons.size())
        return {};

    const auto& b = _buttons[index.row()];

    switch (role)
    {
    case LabelRole:
        return b.label;

    case OperationRole:
        return static_cast<int>(b.op);

    default:
        return {};
    }
}

QHash<int,QByteArray> CalcButtonModel::roleNames() const
{
    return { { LabelRole, "label" }, { OperationRole, "op" } };
}

