import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: page

    property var pendingReports: []
    property alias backButton: backAction
    property alias receiptList: receiptsView

    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"
    property alias popup: popup
    property alias cancelButton: cancelButton
    property var selectedReport: null

    Button {
        id: backAction
        text: qsTr("Back")
    }
    Item {
        id: popup
        anchors.fill: parent
        z: 1
        Rectangle {
            id: background
            anchors.fill: parent
            color: "#66000000"
        }

        Rectangle {
            id: detailsPanel
            x: 210
            y: 140
            width: 480
            height: 320
            radius: 12
            border.color: "#E2E0EC"
            border.width: 1

            Column {
                id: column
                width: 200
                height: 400
                anchors.margins: 20
                anchors.fill: parent

                Text {
                    id: text1
                    width: 142
                    height: 47
                    text: qsTr("DETAILS")
                    font.pixelSize: 36
                    font.bold: true
                }
            }
            Text {
                text: page.selectedReport ? page.selectedReport.itemName : ""
            }
            Text {
                text: page.selectedReport ? "Report #" + page.selectedReport.reportID : ""
            }

            RoundButton {
                id: cancelButton
                x: 418
                y: 20
                width: 42
                height: 31
                text: "X"
                font.bold: true
                font.pointSize: 16
                palette.button: "#FFFFFF"
                palette.buttonText: "#FF0000"
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Label {
            text: "Pending Receipts"
            font.pixelSize: 28
            font.bold: true
            color: "#24223b"
        }

        ListView {
            id: receiptsView

            Layout.fillWidth: true
            Layout.fillHeight: true
            model: page.pendingReports
            spacing: 8
            clip: true

            ScrollBar.vertical: ScrollBar {}

            delegate: Rectangle {
                id: receiptRow
                required property var modelData

                width: receiptsView.width
                height: 76
                radius: 8
                color: "white"
                border.color: "#e2e0ec"

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 14
                    spacing: 16

                    ColumnLayout {
                        Layout.fillWidth: true

                        Label {
                            Layout.fillWidth: true
                            text: receiptRow.modelData.itemName
                            font.bold: true
                            elide: Text.ElideRight
                        }

                        Label {
                            text: "Report #" + receiptRow.modelData.reportID
                        }
                    }

                    ColumnLayout {
                        Layout.fillWidth: true

                        Label {
                            Layout.fillWidth: true
                            text: "Found at " + receiptRow.modelData.location
                            elide: Text.ElideRight
                        }

                        Label {
                            text: "Reported on " + receiptRow.modelData.reportedDate
                        }
                    }
                }
            }

            Label {
                anchors.centerIn: parent
                visible: receiptsView.count === 0
                text: "No pending receipts"
            }
        }
    }
}
