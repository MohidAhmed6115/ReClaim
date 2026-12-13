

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

    property alias loginButton: secondaryAction
    property alias regNo: registrationNumber
    property alias fullName: nameField
    property alias password: passwordField
    property alias contactNumber: contactField
    property alias error: errorLabel
    property alias signUpButton: primaryAction

    ScrollView {
        id: registrationScroll
        anchors.fill: parent
        anchors.margins: 16
        contentWidth: formArea.width
        contentHeight: formCard.implicitHeight + 16
        clip: true

        ScrollBar.vertical: ScrollBar {
            policy: registrationScroll.contentHeight > registrationScroll.height
                    ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
        }

        Item {
            id: formArea
            width: registrationScroll.width - 16
            height: Math.max(registrationScroll.height, formCard.implicitHeight + 16)

            Rectangle {
                id: formCard
                width: Math.min(parent.width - 16, 440)
                height: implicitHeight
                implicitHeight: form.implicitHeight + 48
                anchors.horizontalCenter: parent.horizontalCenter
                y: Math.max(8, Math.floor((registrationScroll.height - height) / 2))
                radius: 10
                color: "white"
                border.color: "#ddd9e8"

                ColumnLayout {
                    id: form
                    anchors.top: parent.top
                    anchors.left: parent.left
                    anchors.right: parent.right
                    anchors.margins: 24
                    spacing: 8

                    Label {
                        Layout.bottomMargin: 12
                        text: qsTr("Create your account")
                        font.pixelSize: 28
                        font.bold: true
                        color: "#24223b"
                    }

                    Label {
                        text: qsTr("Full name")
                        font.bold: true
                    }

                    TextField {
                        id: nameField
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        selectByMouse: true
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
                        text: qsTr("Contact number (optional)")
                        font.bold: true
                    }

                    TextField {
                        id: contactField
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        inputMethodHints: Qt.ImhDialableCharactersOnly
                        selectByMouse: true
                    }

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Department staff may use this number to arrange pickup.")
                        wrapMode: Text.WordWrap
                        color: "#59566f"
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
                        text: qsTr("Create account")
                        highlighted: true
                    }

                    ReClaimButton {
                        id: secondaryAction
                        Layout.alignment: Qt.AlignHCenter
                        text: qsTr("Back to sign in")
                        flat: true
                    }
                }
            }
        }
    }
}
