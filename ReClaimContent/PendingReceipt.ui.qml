import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: page

    property var pendingReports: []
    property alias backButton: backAction
    property alias receiptList: receiptsView
    property alias confirmReceiptButton: confirmReceiptAction
    property string pageTitle: qsTr("Pending Receipts")
    property string emptyMessage: qsTr("No pending receipts")

    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"
    property alias popup: popup
    property alias cancelButton: cancelButton
    property var selectedReport: null

    Item {
        id: popup
        visible: false
        anchors.fill: parent
        z: 1

        Rectangle {
            id: background
            anchors.fill: parent
            color: "#66000000"
        }

        Rectangle {
            id: detailsPanel
            width: 480
            height: 320
            radius: 12
            border.color: "#E2E0EC"
            border.width: 1
            anchors.centerIn: parent

            GridLayout {
                id: grid
                rowSpacing: 9
                columnSpacing: 24
                columns: 2
                anchors.fill: parent
                anchors.leftMargin: 50
                anchors.bottomMargin: 60
                anchors.topMargin: 50

                Label {
                    id: label
                    width: 99
                    height: 35
                    text: qsTr("Name")
                    horizontalAlignment: Text.AlignLeft
                    font.bold: true
                    font.pointSize: 10
                }

                Text {
                    id: itemName
                    width: 156
                    height: 28
                    text: page.selectedReport ? page.selectedReport.itemName : ""
                }

                Label {
                    id: label1
                    width: 99
                    height: 35
                    text: qsTr("ID")
                    horizontalAlignment: Text.AlignLeft
                    font.pointSize: 10
                    font.bold: true
                }

                Text {
                    id: reportID
                    width: 88
                    height: 36
                    text: page.selectedReport ? page.selectedReport.reportID : ""
                }

                Label {
                    id: label2
                    width: 99
                    height: 35
                    text: qsTr("Location")
                    horizontalAlignment: Text.AlignLeft
                    font.pointSize: 10
                    font.bold: true
                }

                Text {
                    id: location
                    width: 49
                    height: 16
                    text: page.selectedReport ? page.selectedReport.location : ""
                }

                Label {
                    id: label3
                    width: 99
                    height: 35
                    text: qsTr("Reported On")
                    horizontalAlignment: Text.AlignLeft
                    font.pointSize: 10
                    font.bold: true
                }

                Text {
                    id: reportedDate
                    width: 49
                    height: 16
                    text: page.selectedReport ? page.selectedReport.reportedDate : ""
                }

                Label {
                    id: label4
                    width: 99
                    height: 35
                    text: qsTr("Color")
                    horizontalAlignment: Text.AlignLeft
                    font.pointSize: 10
                    font.bold: true
                }

                Text {
                    id: itemColor
                    width: 75
                    height: 16
                    text: page.selectedReport ? page.selectedReport.itemColor : ""
                }

                Label {
                    id: label5
                    width: 99
                    height: 35
                    text: qsTr("Brand")
                    horizontalAlignment: Text.AlignLeft
                    font.pointSize: 10
                    font.bold: true
                }

                Text {
                    id: brand
                    width: 102
                    height: 16
                    text: page.selectedReport ? page.selectedReport.brand : ""
                }

                Label {
                    id: label6
                    width: 99
                    height: 35
                    text: qsTr("Model")
                    horizontalAlignment: Text.AlignLeft
                    font.pointSize: 10
                    font.bold: true
                }

                Text {
                    id: model
                    width: 67
                    height: 16
                    text: page.selectedReport ? page.selectedReport.model : ""
                }
            }

            RoundButton {
                id: cancelButton
                x: 438
                y: 0
                width: 42
                height: 31
                text: "X"
                font.bold: true
                font.pointSize: 16
                palette.button: "#FFFFFF"
                palette.buttonText: "#FF0000"
            }

            Button {
                id: confirmReceiptAction

                text: qsTr("Confirm receipt")
                width: 150
                height: 40

                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 16

                enabled: page.selectedReport !== null
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16
        enabled: !popup.visible

        Button {
            id: backAction
            text: qsTr("Back")
        }

        Label {
            text: page.pageTitle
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
                text: page.emptyMessage
            }
        }
    }
}
