import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: page

    property var pendingReports: []
    property alias backButton: backAction
    property alias receiptList: receiptsView
    property alias confirmReceiptButton: confirmReceiptAction
    property alias receiptButtons: receiptGroup
    property string pageTitle: qsTr("Pending Receipts")
    property string emptyMessage: qsTr("No pending receipts")
    property string receiptError: ""

    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"
    property alias popup: popup
    property alias cancelButton: cancelButton
    property var selectedReport: null

    ButtonGroup {
        id: receiptGroup
        exclusive: false
    }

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
            width: Math.min(480, page.width - 32)
            height: errorLabel.visible ? 360 : 320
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
                anchors.rightMargin: 24
                anchors.bottomMargin: errorLabel.visible ? 100 : 60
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

            ReClaimButton {
                id: cancelButton
                anchors.top: parent.top
                anchors.right: parent.right
                width: 42
                height: 36
                horizontalPadding: 6
                verticalPadding: 4
                text: qsTr("×")
                Accessible.name: qsTr("Close details")
                font.pixelSize: 22
                flat: true
            }

            ReClaimButton {
                id: confirmReceiptAction

                text: qsTr("Confirm receipt")
                width: 150
                height: 40

                anchors.horizontalCenter: parent.horizontalCenter
                anchors.bottom: parent.bottom
                anchors.bottomMargin: 16

                enabled: page.selectedReport !== null
                highlighted: true
            }

            Label {
                id: errorLabel
                visible: page.receiptError !== ""
                text: page.receiptError
                color: "#9a3642"
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: confirmReceiptAction.top
                anchors.margins: 12
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
            }
        }
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16
        enabled: !popup.visible

        ReClaimButton {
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

            ScrollBar.vertical: ScrollBar {
                id: receiptScrollBar
            }

            delegate: Rectangle {
                id: receiptRow
                required property var modelData

                width: receiptsView.width - receiptScrollBar.width - 4
                height: 76
                radius: 8
                color: "white"
                border.color: "#e2e0ec"

                Item {
                    anchors.fill: parent
                    anchors.margins: 14

                    ColumnLayout {
                        id: itemColumn
                        anchors.left: parent.left
                        anchors.verticalCenter: parent.verticalCenter
                        width: Math.floor(parent.width * 0.32)

                        Label {
                            Layout.fillWidth: true
                            text: receiptRow.modelData.itemName
                            font.bold: true
                            elide: Text.ElideRight
                        }

                        Label {
                            Layout.fillWidth: true
                            text: qsTr("Report #%1").arg(receiptRow.modelData.reportID)
                            elide: Text.ElideRight
                            color: "#59566f"
                        }
                    }

                    ColumnLayout {
                        anchors.left: itemColumn.right
                        anchors.leftMargin: 16
                        anchors.right: reviewReceiptAction.left
                        anchors.rightMargin: 16
                        anchors.verticalCenter: parent.verticalCenter

                        Label {
                            Layout.fillWidth: true
                            text: qsTr("Found at %1").arg(receiptRow.modelData.location)
                            elide: Text.ElideRight
                        }

                        Label {
                            Layout.fillWidth: true
                            text: qsTr("Reported on %1").arg(receiptRow.modelData.reportedDate)
                            elide: Text.ElideRight
                            color: "#59566f"
                        }
                    }

                    ReClaimButton {
                        id: reviewReceiptAction
                        property var report: receiptRow.modelData
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("Review receipt")
                        ButtonGroup.group: receiptGroup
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
