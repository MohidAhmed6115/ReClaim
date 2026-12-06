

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

    property var currentReport: null
    property alias previousButton: previousButton
    property alias nextButton: nextButton
    property alias backButton: backButton

    RoundButton {
        id: backButton
        x: 34
        y: 32
        width: 206
        height: 76
        text: "<- BACK"
    }

    Rectangle {
        id: currentReport
        x: 528
        y: 346
        width: 792
        height: 274
        color: "#efbcbc"

        Label {
            id: itemName
            x: 16
            y: 24
            width: 416
            height: 89
            font.pointSize: 25
            text: root.currentReport
                  && root.currentReport.itemName ? root.currentReport.itemName : ""
        }

        Label {
            id: label1
            x: 16
            y: 136
            width: 213
            height: 47
            text: qsTr("REPORT TYPE")
            font.pointSize: 25
        }

        Label {
            id: reportType
            x: 16
            y: 189
            width: 323
            height: 37
            font.pointSize: 22
            text: root.currentReport
                  && root.currentReport.reportType ? root.currentReport.reportType : ""
        }

        Label {
            id: label3
            x: 464
            y: 136
            width: 213
            height: 47
            text: qsTr("Submitted")
            font.pointSize: 25
        }

        Label {
            id: reportDate
            x: 464
            y: 189
            width: 312
            height: 39
            font.pointSize: 22
            text: root.currentReport
                  && root.currentReport.reportDate ? root.currentReport.reportDate : ""
        }

        Label {
            id: status
            x: 464
            y: 24
            width: 307
            height: 46
            text: root.currentReport
                  && root.currentReport.status ? root.currentReport.status : ""
            font.pointSize: 25
        }
    }

    Rectangle {
        id: rectangle1
        x: 528
        y: 652
        width: 792
        height: 74
        color: "#ffffff"

        Button {
            id: previousButton
            x: 16
            y: 8
            width: 153
            height: 58
            text: qsTr("Previous")
        }

        Button {
            id: nextButton
            x: 596
            y: 8
            width: 153
            height: 58
            text: qsTr("Next")
        }

        Label {
            id: reportNo
            x: 237
            y: 8
            width: 303
            height: 58
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            font.pointSize: 24
            text: root.currentReport
                  && root.currentReport.reportType ? root.currentReport.reportType : ""
        }
    }
}
