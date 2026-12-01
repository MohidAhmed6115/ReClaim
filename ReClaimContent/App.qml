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
        anchors.rightMargin: -639
        anchors.bottomMargin: -361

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

                    var result = auth.registerationFunc(regNo, name, password)

                    if (result === ""){
                        stackView.pop();
                    } else {
                        screen.error.text = result;
                    }
                }
            }

        }
    }
}

