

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
    property alias error: error
    property alias submitButton: submitButton
    property alias incidentDate: incidentDate
    property alias description: description
    property alias categoryType: categoryType
    property alias model: model
    property alias brand: brand
    property alias location: location
    property alias itemColor: itemColor
    property alias itemName: itemName
    property alias backButton: backButton

    RoundButton {
        id: backButton
        x: 78
        y: 50
        width: 83
        height: 48
        text: "<- BACK"
    }

    TextField {
        id: itemName
        x: 556
        y: 200
        width: 464
        height: 62
        placeholderText: qsTr("Item Name")
    }

    TextField {
        id: itemColor
        x: 556
        y: 298
        width: 464
        height: 62
        placeholderText: qsTr("Color")
    }

    TextField {
        id: location
        x: 556
        y: 396
        width: 464
        height: 62
        placeholderText: qsTr("Location")
    }

    TextField {
        id: brand
        x: 556
        y: 476
        width: 464
        height: 62
        placeholderText: qsTr("Brand (Optional)")
    }

    TextField {
        id: model
        x: 556
        y: 551
        width: 464
        height: 62
        placeholderText: qsTr("Model(Optional)")
    }

    ComboBox {
        id: categoryType
        x: 556
        y: 804
        width: 464
        height: 40
        textRole: "text"
        valueRole: "value"
        model: [{
                "text": "Electornics",
                "value": 1
            }, {
                "text": "Documents",
                "value": 2
            }, {
                "text": "Accessories",
                "value": 3
            }, {
                "text": "Bags",
                "value": 3
            }, {
                "text": "Stationery",
                "value": 3
            }, {
                "text": "Clothing",
                "value": 3
            }, {
                "text": "Keys",
                "value": 3
            }, {
                "text": "Others",
                "value": 3
            }]
    }

    TextArea {
        id: description
        x: 556
        y: 629
        width: 464
        height: 74
        placeholderText: qsTr("Description")
    }

    Button {
        id: submitButton
        x: 671
        y: 917
        width: 200
        height: 58
        text: qsTr("Submit")
    }

    TextField {
        id: incidentDate
        x: 556
        y: 716
        width: 464
        height: 58
        placeholderText: qsTr("Incidence Date (YYYY-MM-DD)")
    }

    Label {
        id: error
        x: 556
        y: 866
        width: 464
        height: 27
        text: qsTr("")
    }
}
