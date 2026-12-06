import QtQuick
import QtQuick.Controls
import ReClaim

Window {
    width: 1920
    height: 1080
    visible: true
    title: "ReClaim"
    StackView {
        id: stackView
        anchors.fill: parent

        initialItem: Login {
            id: loginScreen
        }
    }

    Connections {
        target: loginScreen.registerButton

        function onClicked() {
            stackView.push(registerPage)
        }
    }

    Connections {
        target: loginScreen.dashboardButton

        function onClicked() {
            var regNo = Number(loginScreen.regNo.text);
            var password = loginScreen.password.text;

            var result = auth.loginFunc(regNo,password)

            if (result){
                stackView.replace(dashboardPage);
            } else {
                loginScreen.error.text = "Invalid Credentials";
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
                    var regNo = Number(registerScreen.regNo.text)
                    var name = registerScreen.fullName.text
                    var password = registerScreen.password.text

                    var result = auth.registrationFunc(regNo, name, password)

                    if (result === ""){
                        stackView.pop();
                    } else {
                        registerScreen.error.text = result;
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
                    auth.logoutFunc();
                    itemManager.clearMyReport();
                    stackView.push(loginScreen);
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
                    stackView.push(lostItemPage);
                }
            }

            Connections {
                target: dashboardScreen.myReports

                function onClicked() {
                    const firstReport = itemManager.myReportFunc();
                    stackView.push(myReportsPage, { currentReport: firstReport });
                }
            }

        }
    }

    Component {
        id: lostItemPage

        ReportLostItem {
            id:lostScreen

            Connections {

                target: lostScreen.backButton;

                function onClicked() {
                    stackView.pop();
                }
            }

            Connections {
                target: lostScreen.submitButton;

                function onClicked() {
                    var itemName = lostScreen.itemName.text;
                    var itemColor = lostScreen.itemColor.text;
                    var location = lostScreen.location.text;
                    var category = lostScreen.categoryType.currentValue;
                    var brand = lostScreen.brand.text;
                    var model = lostScreen.model.text;
                    var description = lostScreen.description.text;
                    var incidentDate = lostScreen.incidentDate.text;

                    var result = itemManager.reportFunc(itemName,category,itemColor,brand,model,location,incidentDate,description,1);

                    if(result === ""){
                        stackView.pop();
                    }else {
                        lostScreen.error.text = result;
                    }

                }


            }

        }
    }

    Component {
        id: foundItemPage

        ReportFoundItem {
            id:foundScreen

            Connections {

                target: foundScreen.backButton;

                function onClicked() {
                    stackView.pop();
                }
            }

            Connections {
                target: foundScreen.submitButton;

                function onClicked() {
                    var itemName = foundScreen.itemName.text;
                    var itemColor = foundScreen.itemColor.text;
                    var location = foundScreen.location.text;
                    var category = foundScreen.categoryType.currentValue;
                    var brand = foundScreen.brand.text;
                    var model = foundScreen.model.text;
                    var description = foundScreen.description.text;
                    var incidentDate = foundScreen.incidentDate.text;

                    var result = itemManager.reportFunc(itemName,category,itemColor,brand,model,location,incidentDate,description,2);

                    if(result === ""){
                        stackView.pop();
                    }else {
                        foundScreen.error.text = result;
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

                target: myReportsScreen.backButton;

                function onClicked() {
                    stackView.pop();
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
}
