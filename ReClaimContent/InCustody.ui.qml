import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: page

    property var activeReports: []
    property alias backButton: backAction
    property alias activeList: activeView
    property alias potentialMatchesButton: matchesAction
    property alias inspectButtons: inspectGroup

    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"
    property alias popup: popup
    property alias cancelButton: cancelButton
    property var selectedReport: null

    ButtonGroup {
        id: inspectGroup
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
                anchors.rightMargin: 24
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

            ReClaimButton {
                id: cancelButton
                anchors.right: parent.right
                anchors.top: parent.top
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
                id: matchesAction
                text: qsTr("Potential Matches")
                highlighted: true
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                anchors.margins: 16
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
            text: qsTr("In Custody")
            font.pixelSize: 28
            font.bold: true
            color: "#24223b"
        }

        ListView {
            id: activeView

            Layout.fillWidth: true
            Layout.fillHeight: true
            model: page.activeReports
            spacing: 8
            clip: true

            ScrollBar.vertical: ScrollBar {
                id: activeScrollBar
            }

            delegate: Rectangle {
                id: activeRow
                required property var modelData

                width: activeView.width - activeScrollBar.width - 4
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
                            text: activeRow.modelData.itemName
                            font.bold: true
                            elide: Text.ElideRight
                        }

                        Label {
                            text: qsTr("Report #%1").arg(activeRow.modelData.reportID)
                            color: "#59566f"
                        }
                    }

                    ColumnLayout {
                        anchors.left: itemColumn.right
                        anchors.leftMargin: 16
                        anchors.right: inspectAction.left
                        anchors.rightMargin: 16
                        anchors.verticalCenter: parent.verticalCenter

                        Label {
                            Layout.fillWidth: true
                            text: qsTr("Found at %1").arg(activeRow.modelData.location)
                            elide: Text.ElideRight
                        }

                        Label {
                            Layout.fillWidth: true
                            text: qsTr("Reported on %1").arg(activeRow.modelData.reportedDate)
                            elide: Text.ElideRight
                            color: "#59566f"
                        }
                    }

                    ReClaimButton {
                        id: inspectAction
                        property var report: activeRow.modelData
                        anchors.right: parent.right
                        anchors.verticalCenter: parent.verticalCenter
                        text: qsTr("Review item")
                        ButtonGroup.group: inspectGroup
                    }
                }
            }

            Label {
                anchors.centerIn: parent
                visible: activeView.count === 0
                text: qsTr("No items in custody")
            }
        }
    }
}
