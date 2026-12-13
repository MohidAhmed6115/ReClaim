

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

    property alias registerButton: secondaryAction
    property alias dashboardButton: primaryAction
    property alias regNo: registrationNumber
    property alias password: passwordField
    property alias error: errorLabel

    Rectangle {
        width: Math.min(parent.width - 48, 440)
        height: form.implicitHeight + 48
        anchors.centerIn: parent
        radius: 10
        color: "white"
        border.color: "#ddd9e8"

        ColumnLayout {
            id: form
            anchors.fill: parent
            anchors.margins: 24
            spacing: 8

            Label {
                Layout.bottomMargin: 12
                text: qsTr("ReClaim")
                font.pixelSize: 28
                font.bold: true
                color: "#24223b"
            }

            Label {
                text: qsTr("Registration number")
                font.bold: true
            }

            TextField {
                id: registrationNumber
                Layout.fillWidth: true
                Layout.preferredHeight: 40
                inputMethodHints: Qt.ImhDigitsOnly
                validator: IntValidator { bottom: 1 }
                selectByMouse: true
            }

            Label {
                text: qsTr("Password")
                font.bold: true
            }

            TextField {
                id: passwordField
                Layout.fillWidth: true
                Layout.preferredHeight: 40
                echoMode: TextInput.Password
            }

            Label {
                id: errorLabel
                Layout.fillWidth: true
                visible: text !== ""
                color: "#9a3642"
                wrapMode: Text.WordWrap
            }

            ReClaimButton {
                id: primaryAction
                Layout.fillWidth: true
                Layout.topMargin: 8
                Layout.preferredHeight: 40
                text: qsTr("Sign in")
                highlighted: true
            }

            ReClaimButton {
                id: secondaryAction
                Layout.alignment: Qt.AlignHCenter
                text: qsTr("Create an account")
                flat: true
            }
        }
    }
}
