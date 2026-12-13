

/*
This is a UI file (.ui.qml) that is intended to be edited in Qt Design Studio only.
It is supposed to be strictly declarative and only uses a subset of QML. If you edit
this file manually, you might introduce QML code that is not supported by Qt Design Studio.
Check out https://doc.qt.io/qtcreator/creator-quick-ui-forms.html for details on .ui.qml files.
*/
import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: root
    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"

    property var currentReport: null
    readonly property bool hasReport: currentReport !== null
                                      && currentReport.itemName !== undefined
    property alias previousButton: previousAction
    property alias nextButton: nextAction
    property alias backButton: backAction

    ColumnLayout {
        width: Math.min(parent.width - 48, 720)
        anchors.top: parent.top
        anchors.topMargin: 24
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 16

        RowLayout {
            Layout.fillWidth: true
            spacing: 14

            ReClaimButton {
                id: backAction
                text: qsTr("Back")
            }

            Label {
                Layout.fillWidth: true
                text: qsTr("My Reports")
                font.pixelSize: 28
                font.bold: true
                color: "#24223b"
            }
        }

        Label {
            visible: !root.hasReport
            text: qsTr("You haven’t submitted any reports.")
            color: "#59566f"
        }

        Rectangle {
            Layout.fillWidth: true
            visible: root.hasReport
            implicitHeight: reportDetails.implicitHeight + 40
            color: "white"
            border.color: "#ddd9e8"
            radius: 10

            ColumnLayout {
                id: reportDetails
                anchors.fill: parent
                anchors.margins: 20
                spacing: 10

                Label {
                    Layout.fillWidth: true
                    text: root.hasReport ? root.currentReport.itemName : ""
                    color: "#24223b"
                    font.pixelSize: 22
                    font.bold: true
                    wrapMode: Text.WordWrap
                }

                Label {
                    Layout.fillWidth: true
                    text: root.hasReport
                          ? qsTr("%1 report · %2").arg(root.currentReport.reportType)
                                                   .arg(root.currentReport.status)
                          : ""
                    wrapMode: Text.WordWrap
                }

                Label {
                    text: root.hasReport
                          ? qsTr("Submitted %1").arg(root.currentReport.reportDate) : ""
                    color: "#59566f"
                }
            }
        }

        RowLayout {
            Layout.fillWidth: true
            visible: root.hasReport

            ReClaimButton {
                id: previousAction
                text: qsTr("Previous")
            }

            Item { Layout.fillWidth: true }

            ReClaimButton {
                id: nextAction
                text: qsTr("Next")
            }
        }
    }
}
