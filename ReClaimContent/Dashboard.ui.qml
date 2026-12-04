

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
    property alias logoutButton: logoutButton
    property alias myReports: myReports
    property alias foundItemReport: foundItemReport
    property alias lostItemReport: lostItemReport

    RoundButton {
        id: logoutButton
        x: 1720
        y: 22
        width: 143
        height: 53
        text: "Logout"
        icon.color: "#ff0000"
        icon.cache: false
    }

    RoundButton {
        id: lostItemReport
        x: 205
        y: 121
        width: 615
        height: 662
        radius: 79
        text: "REPORT LOST ITEM"
        font.family: "Arial"
        font.pointSize: 30
        icon.width: 30
    }

    RoundButton {
        id: foundItemReport
        x: 936
        y: 121
        width: 611
        height: 662
        radius: 79
        text: "REPORT FOUND ITEM"
        font.family: "Arial"
        font.pointSize: 30
    }

    RoundButton {
        id: myReports
        x: 198
        y: 812
        width: 1339
        height: 156
        radius: 50
        text: "My Reports"
        font.pointSize: 43
    }
}
