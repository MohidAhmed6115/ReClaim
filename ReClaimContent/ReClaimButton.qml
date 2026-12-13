import QtQuick
import QtQuick.Controls

Button {
    id: control

    implicitWidth: Math.max(96, implicitContentWidth + leftPadding + rightPadding)
    implicitHeight: Math.max(40, implicitContentHeight + topPadding + bottomPadding)
    horizontalPadding: 16
    verticalPadding: 8
    font.pixelSize: 14
    font.weight: Font.DemiBold
    hoverEnabled: true

    contentItem: Text {
        text: control.text
        font: control.font
        color: !control.enabled ? "#746f86" : control.highlighted ? "white" : "#382e65"
        textFormat: Text.PlainText
        horizontalAlignment: Text.AlignHCenter
        verticalAlignment: Text.AlignVCenter
        elide: Text.ElideRight
    }

    background: Rectangle {
        radius: 7
        color: {
            if (!control.enabled)
                return "#f1eff6"
            if (control.highlighted) {
                if (control.down)
                    return "#342b71"
                return control.hovered ? "#3f367e" : "#48408a"
            }
            if (control.down)
                return "#ddd9ee"
            if (control.hovered)
                return "#e8e4f5"
            return control.flat ? "transparent" : "#f0edf8"
        }
        border.color: control.visualFocus ? (control.highlighted ? "#c2baed" : "#48408a")
                    : control.highlighted || control.flat || !control.enabled ? "transparent" : "#dfdaee"
        border.width: control.visualFocus ? 2 : 1
    }
}
