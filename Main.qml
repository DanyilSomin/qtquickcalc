import QtQuick

Window
{
    width: 360
    height: 480
    minimumWidth: 200
    minimumHeight: 300

    visible: true
    color: "black"
    title: "QtQuick Calc"

    Calc
    {
        calcModel: extCalcModel
        calcButtonPanelModel: extCalcButtonPanelModel

        anchors.fill: parent
        anchors.margins: 2
    }
}
