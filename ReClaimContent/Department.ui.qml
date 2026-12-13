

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

    property alias logoutButton: logoutAction
    property alias pendingReceipt: pendingReceipt
    property alias inCustody: inCustody
    property alias claimsReturns: claimsReturns

    ColumnLayout {
        width: Math.min(parent.width - 48, 1040)
        anchors.top: parent.top
        anchors.topMargin: 32
        anchors.horizontalCenter: parent.horizontalCenter
        spacing: 24

        RowLayout {
            Layout.fillWidth: true

            Label {
                Layout.fillWidth: true
                text: qsTr("Department")
                font.pixelSize: 30
                font.bold: true
                color: "#24223b"
            }

            ReClaimButton {
                id: logoutAction
                text: qsTr("Log out")
            }
        }

        RowLayout {
            Layout.fillWidth: true
            spacing: 14

                ReClaimButton {
                    id: pendingReceipt
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.preferredHeight: 110
                    text: qsTr("Pending Receipts")
                    font.pixelSize: 16
                    font.bold: true
                }
                ReClaimButton {
                    id: inCustody
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.preferredHeight: 110
                    text: qsTr("In Custody")
                    font.pixelSize: 16
                    font.bold: true
                }
                ReClaimButton {
                    id: claimsReturns
                    Layout.fillWidth: true
                    Layout.preferredWidth: 1
                    Layout.preferredHeight: 110
                    text: qsTr("Claims & Returns")
                    font.pixelSize: 16
                    font.bold: true
                }
        }
    }
}
