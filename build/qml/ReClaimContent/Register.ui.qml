

/*
This is a UI file (.ui.qml) that is intended to be edited in Qt Design Studio only.
It is supposed to be strictly declarative and only uses a subset of QML. If you edit
this file manually, you might introduce QML code that is not supported by Qt Design Studio.
Check out https://doc.qt.io/qtcreator/creator-quick-ui-forms.html for details on .ui.qml files.
*/
import QtQuick
import QtQuick.Controls

Rectangle {
    id: root
    width: 1920
    height: 1080

    property alias loginButton: loginButton
    property alias regNo: regNo
    property alias fullName: fullName
    property alias password: password
    property alias error: error
    property alias signUpButton: signUpButton

    TextField {
        id: regNo
        x: 790
        y: 324
        width: 358
        height: 56
        text: "Enter Your Register Number"
        placeholderText: qsTr("Text Field")
    }

    TextField {
        id: fullName
        x: 790
        y: 396
        width: 358
        height: 56
        text: "Enter Your Full Name"
        placeholderText: qsTr("Text Field")
    }

    TextField {
        id: password
        x: 790
        y: 479
        width: 358
        height: 56
        text: "Enter Your Password"
        placeholderText: qsTr("Text Field")
    }

    RoundButton {
        id: signUpButton
        x: 873
        y: 591
        width: 175
        height: 50
        text: "Sign Up"
    }

    Button {
        id: loginButton
        x: 780
        y: 562
        width: 193
        height: 16
        opacity: 0.6
        text: qsTr("Already have an account? Log In")
        icon.color: "#ffffff"
    }

    Label {
        id: error
        x: 790
        y: 541
        width: 358
        height: 16
        text: qsTr("Label")
    }
}
