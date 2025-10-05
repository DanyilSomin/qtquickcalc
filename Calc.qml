import QtQuick
import QtQuick.Layouts

Item
{
    property var calcModel
    property var calcButtonPanelModel

    ColumnLayout
    {
        anchors.fill: parent
        anchors.margins: 2

        DisplayPanel
        {
            labelText: calcModel.display
            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: 1
        }

        CalcButtonPanel
        {
            panelModel: calcButtonPanelModel

            Layout.fillWidth: true
            Layout.fillHeight: true
            Layout.preferredHeight: 3

            onCalcButtonClicked: function(op) {
                calcModel.press(op)
            }
        }
    }
}
