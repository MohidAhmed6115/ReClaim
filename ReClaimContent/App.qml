import QtQuick
import QtQuick.Controls
import ReClaim

Window {
    width: 1280
    height: 720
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
                    var regNo = Number(screen.regNo.text)
                    var name = screen.fullName.text
                    var password = screen.password.text

                    var result = registerFunc(regNo, name, password)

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

