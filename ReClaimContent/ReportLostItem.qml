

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

    property alias error: errorLabel
    property alias submitButton: submitAction
    property alias incidentDate: incidentDateField
    property alias description: descriptionField
    property alias categoryType: categoryField
    property alias model: modelField
    property alias brand: brandField
    property alias location: locationField
    property alias itemColor: colorField
    property alias itemName: itemField
    property alias backButton: backAction

    ScrollView {
        id: formScroll
        anchors.fill: parent
        anchors.margins: 24
        contentWidth: availableWidth
        contentHeight: formContent.implicitHeight
        clip: true

        ScrollBar.vertical: ScrollBar {
            policy: formScroll.contentHeight > formScroll.availableHeight
                    ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
        }

        Item {
            width: formScroll.availableWidth
            implicitHeight: formContent.implicitHeight

            ColumnLayout {
                id: formContent
                width: Math.min(parent.width, 720)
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
                        text: qsTr("Report Lost Item")
                        font.pixelSize: 28
                        font.bold: true
                        color: "#24223b"
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    implicitHeight: fields.implicitHeight + 40
                    radius: 10
                    color: "white"
                    border.color: "#ddd9e8"

                    ColumnLayout {
                        id: fields
                        anchors.fill: parent
                        anchors.margins: 20
                        spacing: 9

                        GridLayout {
                            Layout.fillWidth: true
                            columns: 2
                            uniformCellWidths: true
                            columnSpacing: 16
                            rowSpacing: 6

                            Label { text: qsTr("Item name") }
                            Label { text: qsTr("Category") }

                            TextField {
                                id: itemField
                                Layout.fillWidth: true
                            }

                            ComboBox {
                                id: categoryField
                                Layout.fillWidth: true
                                textRole: "text"
                                valueRole: "value"
                                model: [
                                    { text: qsTr("Electronics"), value: 1 },
                                    { text: qsTr("Documents"), value: 2 },
                                    { text: qsTr("Accessories"), value: 3 },
                                    { text: qsTr("Bags"), value: 4 },
                                    { text: qsTr("Stationery"), value: 5 },
                                    { text: qsTr("Clothing"), value: 6 },
                                    { text: qsTr("Keys"), value: 7 },
                                    { text: qsTr("Others"), value: 8 }
                                ]
                            }

                            Label { text: qsTr("Color") }
                            Label { text: qsTr("Last seen at") }

                            TextField {
                                id: colorField
                                Layout.fillWidth: true
                            }

                            TextField {
                                id: locationField
                                Layout.fillWidth: true
                            }

                            Label { text: qsTr("Brand (optional)") }
                            Label { text: qsTr("Model (optional)") }

                            TextField {
                                id: brandField
                                Layout.fillWidth: true
                            }

                            TextField {
                                id: modelField
                                Layout.fillWidth: true
                            }
                        }

                        Label { text: qsTr("Date lost") }

                        TextField {
                            id: incidentDateField
                            Layout.fillWidth: true
                            placeholderText: qsTr("YYYY-MM-DD")
                        }

                        Label { text: qsTr("Private description") }

                        TextArea {
                            id: descriptionField
                            Layout.fillWidth: true
                            Layout.preferredHeight: 64
                            wrapMode: TextEdit.Wrap

                            background: Rectangle {
                                color: "white"
                                border.color: descriptionField.activeFocus ? "#48408a" : "#d8d5e5"
                            }
                        }

                        Label {
                            id: errorLabel
                            Layout.fillWidth: true
                            visible: text !== ""
                            wrapMode: Text.WordWrap
                            color: "#9a3642"
                        }

                        ReClaimButton {
                            id: submitAction
                            Layout.alignment: Qt.AlignRight
                            text: qsTr("Submit report")
                            highlighted: true
                        }
                    }
                }
            }
        }
    }
}
