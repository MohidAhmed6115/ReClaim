import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: page

    property int foundReportID: 0
    property var matches: []
    property alias backButton: backAction

    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Button {
            id: backAction
            text: qsTr("Back")
        }

        Label {
            text: qsTr("Potential Matches")
            font.pixelSize: 28
            font.bold: true
            color: "#24223b"
        }

        Label {
            visible: page.foundReportID > 0
            text: qsTr("Found report #%1").arg(page.foundReportID)
            color: "#59566f"
        }

        ListView {
            id: matchesView

            Layout.fillWidth: true
            Layout.fillHeight: true
            model: page.matches
            spacing: 8
            clip: true

            ScrollBar.vertical: ScrollBar {}

            delegate: Rectangle {
                id: matchRow
                required property var modelData

                width: matchesView.width
                height: 64
                radius: 8
                color: "white"
                border.color: "#e2e0ec"

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 16

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Lost report #%1").arg(
                                  matchRow.modelData.reportID)
                        font.bold: true
                        color: "#24223b"
                    }

                    Label {
                        text: qsTr("%1% match").arg(
                                  matchRow.modelData.matchPercent.toFixed(1))
                        font.bold: true
                        color: "#5144a5"
                    }
                }
            }

            Label {
                anchors.centerIn: parent
                visible: matchesView.count === 0
                text: qsTr("No potential matches found")
                color: "#59566f"
            }
        }
    }
}
