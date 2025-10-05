import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

RoundButton
{
    // Wrap text into label to make it responsive without polish error
    contentItem: Label
    {
        text: parent.text
        anchors.fill: parent
        font.pixelSize: 1000
        minimumPixelSize: 6
        fontSizeMode: Text.Fit
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
    }
}

