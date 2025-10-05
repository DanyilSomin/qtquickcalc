#pragma once

#include "calcbuttons.h"

#include <QAbstractListModel>
#include <QtQml/qqmlregistration.h>

class CalcButtonModel : public QAbstractListModel
{
    Q_OBJECT
    QML_ELEMENT

public:
    enum Roles { LabelRole = Qt::UserRole + 1, OperationRole };
    Q_ENUM(Roles)

    explicit CalcButtonModel(QObject* parent = nullptr);

    int rowCount(const QModelIndex& parent = {}) const override;
    QVariant data(const QModelIndex& index, int role) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    struct Button
    {
        QString label;
        CalcButtons op;
    };

    QList<Button> _buttons;
};
