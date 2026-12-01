

/*
This is a UI file (.ui.qml) that is intended to be edited in Qt Design Studio only.
It is supposed to be strictly declarative and only uses a subset of QML. If you edit
this file manually, you might introduce QML code that is not supported by Qt Design Studio.
Check out https://doc.qt.io/qtcreator/creator-quick-ui-forms.html for details on .ui.qml files.
*/
import QtQuick
import QtQuick.Controls
import ReClaim

Rectangle {
    id: rectangle
    width: Constants.width
    height: Constants.height

    color: Constants.backgroundColor

    property alias registerButton: registerButton
    property alias dashboardButton: dashbaordButton
    property alias regNo: regNo
    property alias password: password
    property alias error: error

    TextField {
        id: regNo
        x: 781
        y: 246
        width: 544
        height: 103
        placeholderText: qsTr("Enter your Register Number here")
    }

    TextField {
        id: password
        x: 781
        y: 396
        width: 544
        height: 103
        placeholderText: qsTr("Enter Your Password Here")
    }

    RoundButton {
        id: dashbaordButton
        x: 932
        y: 575
        width: 243
        height: 63
        text: "Login"
    }

    Button {
        id: registerButton
        x: 773
        y: 524
        width: 187
        height: 19
        text: qsTr("Don't have an account? Sign Up")
    }

    Label {
        id: error
        x: 781
        y: 505
        width: 528
        height: 16
    }
    states: [
        State {
            name: "clicked"
        }
    ]
}
