import QtQuick
import QtQuick.Layouts
import QtQuick.Controls

Item {
    property var panelModel

    signal calcButtonClicked(int op)

    GridLayout
    {
        anchors.fill: parent
        columns: 4

        property int defaultSpacing: 2
        columnSpacing: defaultSpacing
        rowSpacing: defaultSpacing

        Repeater
        {
            model: panelModel

            delegate: CalcButton
            {
                text: model.label
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth:  1
                Layout.preferredHeight: 1

                onClicked: calcButtonClicked(model.op)
            }
        }
    }
}

