import QtQuick
import QtQuick.Controls
import ReClaim

Window {
    id: app

    width: Math.min(1240, Screen.desktopAvailableWidth)
    height: Math.min(800, Screen.desktopAvailableHeight)
    minimumWidth: 720
    minimumHeight: 520
    visible: true
    title: "ReClaim"

    palette.window: "#f6f6fb"
    palette.windowText: "#24223b"
    palette.text: "#24223b"
    palette.buttonText: "#24223b"
    palette.button: "#eeedf5"
    palette.base: "#ffffff"
    palette.dark: "#48408a"
    palette.brightText: "#ffffff"
    palette.highlight: "#48408a"
    palette.highlightedText: "#ffffff"
    palette.mid: "#d8d5e5"

    function signIn(screen) {
        const regNo = Number(screen.regNo.text)

        if (!auth.loginFunc(regNo, screen.password.text)) {
            screen.error.text = qsTr("Invalid registration number or password.")
            return
        }

        if (auth.isDepartment()) {
            stackView.replace(departmentPage)
        } else {
            stackView.replace(dashboardPage)
        }
    }

    function signOut() {
        auth.logoutFunc()
        itemManager.clearMyReport()
        stackView.replace(loginPage)
    }

    function submitReport(screen, reportType) {
        const itemName = screen.itemName.text.trim()
        const itemColor = screen.itemColor.text.trim()
        const brand = screen.brand.text.trim()
        const model = screen.model.text.trim()
        const location = screen.location.text.trim()
        const date = screen.incidentDate.text.trim()
        // Each report occupies one line in Reports.txt.
        const description = screen.description.text.trim().replace(/[\r\n]+/g, " ")
        const fields = [itemName, itemColor, brand, model, location, date, description]
        for (var i = 0; i < fields.length; i++) {
            if (fields[i].indexOf("|") !== -1) {
                screen.error.text = qsTr("Remove the | character from your report.")
                return
            }
        }

        const result = itemManager.reportFunc(itemName, screen.categoryType.currentValue,
                                              itemColor, brand, model, location,
                                              date, description, reportType)
        if (result === "")
            stackView.pop()
        else
            screen.error.text = result
    }

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginPage
    }

    Component {
        id: loginPage

        Login {
            id: loginScreen

            password.onAccepted: app.signIn(loginScreen)

            Connections {
                target: loginScreen.registerButton

                function onClicked() {
                    stackView.push(registerPage)
                }
            }

            Connections {
                target: loginScreen.dashboardButton

                function onClicked() {
                    app.signIn(loginScreen)
                }
            }
        }
    }

    Component {
        id: registerPage

        Register {
            id: registerScreen

            Connections {
                target: registerScreen.loginButton

                function onClicked() {
                    stackView.pop()
                }
            }

            Connections {
                target: registerScreen.signUpButton

                function onClicked() {
                    const regNo = Number(registerScreen.regNo.text)
                    const name = registerScreen.fullName.text.trim()
                    const password = registerScreen.password.text
                    if (!registerScreen.regNo.acceptableInput) {
                        registerScreen.error.text = qsTr("Enter a valid registration number.")
                        return
                    }
                    if (name.indexOf("|") !== -1) {
                        registerScreen.error.text = qsTr("Remove the | character from your name.")
                        return
                    }
                    const result = auth.registrationFunc(regNo, name, password,
                                                         registerScreen.contactNumber.text)

                    if (result === "") {
                        stackView.pop()
                    } else {
                        registerScreen.error.text = result
                    }
                }
            }
        }
    }

    Component {
        id: dashboardPage

        Dashboard {
            id: dashboardScreen

            Connections {
                target: dashboardScreen.logoutButton

                function onClicked() {
                    app.signOut()
                }
            }

            Connections {
                target: dashboardScreen.foundItemReport

                function onClicked() {
                    stackView.push(foundItemPage)
                }
            }

            Connections {
                target: dashboardScreen.lostItemReport

                function onClicked() {
                    stackView.push(lostItemPage)
                }
            }

            Connections {
                target: dashboardScreen.myReports

                function onClicked() {
                    const firstReport = itemManager.myReportFunc()
                    stackView.push(myReportsPage, { currentReport: firstReport })
                }
            }
        }
    }

    Component {
        id: lostItemPage

        ReportLostItem {
            id: lostScreen

            Connections {
                target: lostScreen.backButton

                function onClicked() {
                    stackView.pop()
                }
            }

            Connections {
                target: lostScreen.submitButton

                function onClicked() {
                    app.submitReport(lostScreen, 1)
                }
            }
        }
    }

    Component {
        id: foundItemPage

        ReportFoundItem {
            id: foundScreen

            Connections {
                target: foundScreen.backButton

                function onClicked() {
                    stackView.pop()
                }
            }

            Connections {
                target: foundScreen.submitButton

                function onClicked() {
                    app.submitReport(foundScreen, 2)
                }
            }
        }
    }

    Component {
        id: myReportsPage

        MyReports {
            id: myReportsScreen

            Connections {
                target: myReportsScreen.backButton

                function onClicked() {
                    stackView.pop()
                }
            }

            Connections {
                target: myReportsScreen.nextButton

                function onClicked() {
                    myReportsScreen.currentReport = itemManager.nextReport()
                }
            }

            Connections {
                target: myReportsScreen.previousButton

                function onClicked() {
                    myReportsScreen.currentReport = itemManager.prevReport()
                }
            }
        }
    }

    Component {
        id: departmentPage

        Department {
            logoutButton.onClicked: app.signOut()

            pendingReceipt.onClicked: stackView.push(pendingReceiptsPage, {
                pendingReports: itemManager.pendingReceipts()
            })
            inCustody.onClicked: stackView.push(activeReportsPage, {
                activeReports: itemManager.activeReports()
            })
            claimsReturns.onClicked: stackView.push(claimsReturnsPage, {
                approvedClaims: itemManager.approvedClaims(),
                returnedClaims: itemManager.returnedClaims()
            })
        }
    }

    Component {
        id: activeReportsPage

        InCustody {
            id: activeScreen

            backButton.onClicked: stackView.pop()
            cancelButton.onClicked: activeScreen.popup.visible = false

            Connections {
                target: activeScreen.inspectButtons

                function onClicked(button) {
                    activeScreen.selectedReport = button.report
                    activeScreen.popup.visible = true
                }
            }

            potentialMatchesButton.onClicked: {
                const report = activeScreen.selectedReport
                if (!report)
                    return

                const reportID = report.reportID
                activeScreen.popup.visible = false

                stackView.push(potentialMatchesPage, {
                    foundReportID: reportID,
                    matches: itemManager.potentialMatches(reportID)
                })
            }

            MouseArea {
                id: activeClickArea
                parent: activeScreen.activeList
                anchors.fill: parent
                z: 1
                acceptedButtons: Qt.RightButton

                onClicked: function(mouse) {
                    const list = activeScreen.activeList
                    const point = activeClickArea.mapToItem(
                        list.contentItem, mouse.x, mouse.y
                    )
                    const rowIndex = list.indexAt(point.x, point.y)

                    if (rowIndex < 0)
                        return

                    activeScreen.selectedReport = activeScreen.activeReports[rowIndex]
                    activeScreen.popup.visible = true
                }
            }
        }
    }

    Component {
        id: potentialMatchesPage

        PotentialMatches {
            id: matchesScreen

            backButton.onClicked: stackView.pop()

            Connections {
                target: matchesScreen.claimButtons

                function onClicked(button) {
                    if (itemManager.createClaimFunc(matchesScreen.foundReportID, button.lostReportID)) {
                        matchesScreen.claimMessage = qsTr("Pending claim created.")
                        matchesScreen.matches = itemManager.potentialMatches(matchesScreen.foundReportID)
                    } else {
                        matchesScreen.claimMessage = qsTr("Could not create the claim.")
                    }
                }
            }
        }
    }

    Component {
        id: claimsReturnsPage

        ClaimsReturns {
            id: claimsScreen

            function showNextClaim() {
                const claim = itemManager.getNextPendingClaim()
                claimsScreen.pendingClaim = claim && claim.claimID > 0 ? claim : null
            }

            function decideClaim(approved) {
                if (!claimsScreen.hasPendingClaim)
                    return

                const claimID = claimsScreen.pendingClaim.claimID
                if (itemManager.reviewClaimFunc(claimID, approved)) {
                    claimsScreen.message = approved ? qsTr("Claim approved.") : qsTr("Claim rejected.")
                    claimsScreen.approvedClaims = itemManager.approvedClaims()
                } else {
                    claimsScreen.message = qsTr("Could not save the decision.")
                }
                claimsScreen.showNextClaim()
            }

            backButton.onClicked: stackView.pop()
            Component.onCompleted: claimsScreen.showNextClaim()

            approveButton.onClicked: claimsScreen.decideClaim(true)
            rejectButton.onClicked: claimsScreen.decideClaim(false)

            Connections {
                target: claimsScreen.returnButtons

                function onClicked(button) {
                    returnDialog.claimID = button.claimID
                    returnDialog.open()
                }
            }

            Dialog {
                id: returnDialog
                property int claimID: 0

                parent: claimsScreen
                anchors.centerIn: parent
                width: 400
                title: qsTr("Confirm Return")
                modal: true

                footer: DialogButtonBox {
                    alignment: Qt.AlignRight
                    spacing: 8
                    padding: 12

                    ReClaimButton {
                        text: qsTr("Cancel")
                        DialogButtonBox.buttonRole: DialogButtonBox.RejectRole
                    }

                    ReClaimButton {
                        text: qsTr("Confirm return")
                        highlighted: true
                        DialogButtonBox.buttonRole: DialogButtonBox.AcceptRole
                    }
                }

                Label {
                    width: parent.width
                    text: qsTr("Confirm that the item has been handed to the claimant.")
                    wrapMode: Text.WordWrap
                }

                onAccepted: {
                    if (itemManager.confirmReturnFunc(claimID)) {
                        claimsScreen.message = qsTr("Return recorded. Both reports are recovered.")
                        claimsScreen.approvedClaims = itemManager.approvedClaims()
                        claimsScreen.returnedClaims = itemManager.returnedClaims()
                    } else {
                        claimsScreen.message = qsTr("Could not record the return.")
                    }
                }
            }
        }
    }

    Component {
        id: pendingReceiptsPage

        PendingReceipt {
            id: receiptScreen

            backButton.onClicked: stackView.pop()
            cancelButton.onClicked: {
                receiptScreen.receiptError = ""
                receiptScreen.popup.visible = false
            }

            Connections {
                target: receiptScreen.receiptButtons

                function onClicked(button) {
                    receiptScreen.selectedReport = button.report
                    receiptScreen.receiptError = ""
                    receiptScreen.popup.visible = true
                }
            }

            confirmReceiptButton.onClicked: {
                const report = receiptScreen.selectedReport
                if (!report)
                    return

                const activeStatus = 1
                const updated = itemManager.changeStatusFunc(
                    report.reportID, report.category, activeStatus
                )

                if (!updated) {
                    receiptScreen.receiptError = qsTr("Could not confirm receipt. Please try again.")
                    return
                }

                receiptScreen.popup.visible = false
                receiptScreen.selectedReport = null
                receiptScreen.pendingReports = itemManager.pendingReceipts()
            }

            MouseArea {
                id: receiptClickArea
                parent: receiptScreen.receiptList
                anchors.fill: parent
                z: 1
                acceptedButtons: Qt.RightButton

                onClicked: function(mouse) {
                    const list = receiptScreen.receiptList
                    const point = receiptClickArea.mapToItem(
                        list.contentItem, mouse.x, mouse.y
                    )
                    const rowIndex = list.indexAt(point.x, point.y)

                    if (rowIndex < 0)
                        return

                    receiptScreen.selectedReport = receiptScreen.pendingReports[rowIndex]
                    receiptScreen.receiptError = ""
                    receiptScreen.popup.visible = true
                }
            }
        }
    }
}
