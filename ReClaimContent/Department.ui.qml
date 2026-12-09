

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
    property alias claimsReturns: claimsReturns
    property alias potentialMatches: potentialMatches
    property alias inCustody: inCustody
    property alias pendingReceipt: pendingReceipt

    Button {
        id: pendingReceipt
        x: 142
        y: 247
        width: 289
        height: 116
        text: qsTr("Pending Receipts")
    }

    Button {
        id: inCustody
        x: 593
        y: 247
        width: 289
        height: 116
        text: qsTr("In Custody")
    }

    Button {
        id: potentialMatches
        x: 1041
        y: 247
        width: 289
        height: 116
        text: "Potential Matches"
    }

    Button {
        id: claimsReturns
        x: 1485
        y: 247
        width: 289
        height: 116
        text: qsTr("Claims & Returns")
    }

    RoundButton {
        id: logoutButton
        x: 1707
        y: 44
        width: 154
        height: 47
        text: "Logout"
    }
}
