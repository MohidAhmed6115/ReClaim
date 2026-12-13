import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Rectangle {
    id: page

    property var pendingClaim: null
    property var approvedClaims: []
    property string message: ""
    readonly property bool hasPendingClaim: pendingClaim !== null
                                            && pendingClaim.claimID !== undefined
    property alias backButton: backAction
    property alias approveButton: approveAction
    property alias rejectButton: rejectAction
    property alias returnButtons: returnGroup

    implicitWidth: 900
    implicitHeight: 600
    color: "#f6f6fb"

    ButtonGroup {
        id: returnGroup
        exclusive: false
    }

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 24
        spacing: 16

        Button {
            id: backAction
            text: qsTr("Back")
        }

        Label {
            text: qsTr("Claims & Returns")
            font.pixelSize: 28
            font.bold: true
            color: "#24223b"
        }

        Label {
            Layout.fillWidth: true
            visible: page.message !== ""
            text: page.message
            wrapMode: Text.WordWrap
            color: "#5144a5"
        }

        RowLayout {
            Layout.fillWidth: true
            Layout.fillHeight: true
            spacing: 16

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 440
                radius: 8
                border.color: "#e2e0ec"
                color: "white"

                ColumnLayout {
                    id: pendingLayout
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 10

                    Label {
                        text: qsTr("Pending review")
                        font.pixelSize: 20
                        font.bold: true
                        color: "#24223b"
                    }

                    Label {
                        Layout.fillWidth: true
                        visible: !page.hasPendingClaim
                        text: qsTr("No pending claims")
                        color: "#59566f"
                        wrapMode: Text.WordWrap
                    }

                    Label {
                        Layout.fillWidth: true
                        visible: page.hasPendingClaim
                        text: page.hasPendingClaim
                              ? qsTr("Claim #%1 · Claimant #%2").arg(page.pendingClaim.claimID)
                                                                   .arg(page.pendingClaim.claimantID)
                              : ""
                        font.bold: true
                        wrapMode: Text.WordWrap
                    }

                    ScrollView {
                        id: claimDetails
                        visible: page.hasPendingClaim
                        Layout.fillWidth: true
                        Layout.preferredHeight: claimDescription.implicitHeight
                        Layout.maximumHeight: Math.max(0, pendingLayout.height - 130)
                        contentWidth: availableWidth
                        contentHeight: claimDescription.implicitHeight
                        clip: true

                        Label {
                            id: claimDescription
                            width: claimDetails.availableWidth
                            wrapMode: Text.WordWrap
                            color: "#59566f"
                            text: page.hasPendingClaim
                                  ? qsTr("Found report #%1 — %2\n%3\n\nLost report #%4 — %5\n%6")
                                    .arg(page.pendingClaim.foundReportID)
                                    .arg(page.pendingClaim.foundName)
                                    .arg(page.pendingClaim.foundDescription)
                                    .arg(page.pendingClaim.lostReportID)
                                    .arg(page.pendingClaim.lostName)
                                    .arg(page.pendingClaim.lostDescription)
                                  : ""
                        }
                    }

                    RowLayout {
                        visible: page.hasPendingClaim

                        Button {
                            id: approveAction
                            text: qsTr("Approve")
                        }

                        Button {
                            id: rejectAction
                            text: qsTr("Reject")
                        }
                    }

                    Item {
                        Layout.fillHeight: true
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.preferredWidth: 440
                radius: 8
                border.color: "#e2e0ec"
                color: "white"

                ColumnLayout {
                    anchors.fill: parent
                    anchors.margins: 16
                    spacing: 10

                    Label {
                        text: qsTr("Approved claims")
                        font.pixelSize: 20
                        font.bold: true
                        color: "#24223b"
                    }

                    ListView {
                        id: approvedView

                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        model: page.approvedClaims
                        clip: true
                        spacing: 8

                        ScrollBar.vertical: ScrollBar {}

                        delegate: Rectangle {
                            id: approvedRow
                            required property var modelData

                            width: approvedView.width
                            height: 78
                            radius: 8
                            color: "#f6f6fb"

                            RowLayout {
                                anchors.fill: parent
                                anchors.margins: 10
                                spacing: 8

                                ColumnLayout {
                                    Layout.fillWidth: true

                                    Label {
                                        Layout.fillWidth: true
                                        text: qsTr("Claim #%1").arg(approvedRow.modelData.claimID)
                                        font.bold: true
                                    }

                                    Label {
                                        Layout.fillWidth: true
                                        text: qsTr("Found #%1 · Lost #%2").arg(approvedRow.modelData.foundReportID)
                                                                         .arg(approvedRow.modelData.lostReportID)
                                        elide: Text.ElideRight
                                    }
                                }

                                Button {
                                    property int claimID: approvedRow.modelData.claimID
                                    text: qsTr("Confirm Return")
                                    ButtonGroup.group: returnGroup
                                }
                            }
                        }

                        Label {
                            anchors.centerIn: parent
                            visible: approvedView.count === 0
                            text: qsTr("No approved claims")
                            color: "#59566f"
                        }
                    }
                }
            }
        }
    }
}
