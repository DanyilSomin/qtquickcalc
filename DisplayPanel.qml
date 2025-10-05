import QtQuick
import QtQuick.Controls

Item
{
    property string labelText

    Label
    {
        anchors.fill: parent
        text: labelText
        color: "white"

        fontSizeMode: Text.Fit
        minimumPixelSize: 10
        font.pixelSize: 1000

        horizontalAlignment: Text.AlignRight
        verticalAlignment: Text.AlignBottom
    }
}
