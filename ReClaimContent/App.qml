import QtQuick
import QtQuick.Controls
import ReClaim

Window {
    id: app

    width: 1920
    height: 1080
    visible: true
    title: "ReClaim"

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

    StackView {
        id: stackView
        anchors.fill: parent
        initialItem: loginPage
    }

    Component {
        id: loginPage

        Login {
            id: loginScreen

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
                    const name = registerScreen.fullName.text
                    const password = registerScreen.password.text
                    const result = auth.registrationFunc(regNo, name, password)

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
                    const result = itemManager.reportFunc(
                        lostScreen.itemName.text,
                        lostScreen.categoryType.currentValue,
                        lostScreen.itemColor.text,
                        lostScreen.brand.text,
                        lostScreen.model.text,
                        lostScreen.location.text,
                        lostScreen.incidentDate.text,
                        lostScreen.description.text,
                        1
                    )

                    if (result === "") {
                        stackView.pop()
                    } else {
                        lostScreen.error.text = result
                    }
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
                    const result = itemManager.reportFunc(
                        foundScreen.itemName.text,
                        foundScreen.categoryType.currentValue,
                        foundScreen.itemColor.text,
                        foundScreen.brand.text,
                        foundScreen.model.text,
                        foundScreen.location.text,
                        foundScreen.incidentDate.text,
                        foundScreen.description.text,
                        2
                    )

                    if (result === "") {
                        stackView.pop()
                    } else {
                        foundScreen.error.text = result
                    }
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
            // logoutButton.onClicked: app.signOut()

            pendingReceipt.onClicked: stackView.push(pendingReceiptsPage, {
                pendingReports: itemManager.pendingReceipts()
            })
            inCustody.onClicked: stackView.push(activeReportsPage, {
                activeReports: itemManager.activeReports()
            })
        }
    }

    Component {
        id: activeReportsPage

        InCustody {
            id: activeScreen

            backButton.onClicked: stackView.pop()
            cancelButton.onClicked: activeScreen.popup.visible = false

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
            backButton.onClicked: stackView.pop()
        }
    }

    Component {
        id: pendingReceiptsPage

        PendingReceipt {
            id: receiptScreen

            backButton.onClicked: stackView.pop()
            cancelButton.onClicked: receiptScreen.popup.visible = false

            confirmReceiptButton.onClicked: {
                const report = receiptScreen.selectedReport
                if (!report)
                    return

                const activeStatus = 1
                const updated = itemManager.changeStatusFunc(
                    report.reportID, report.category, activeStatus
                )

                if (!updated) {
                    console.warn("Could not confirm receipt for report", report.reportID)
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
                    receiptScreen.popup.visible = true
                }
            }
        }
    }
}
