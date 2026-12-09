#pragma once
#include <QObject>
#include <QString>
#include <stdexcept>
#include "../core/Authentication.h"

class AuthenticationBridge : public QObject
{
    Q_OBJECT
private:
    Authentication auth;

public:
    AuthenticationBridge() {}

    Q_INVOKABLE bool loginFunc(int regNo, QString password)
    {
        return auth.loginUser(regNo, password.toStdString());
    }

    int getCurrentUserID() const
    {
        return auth.getCurrentUserID();
    }

    Q_INVOKABLE QString registrationFunc(int regNo, QString fullName, QString Password)
    {

        try
        {
            auth.registerUser(regNo, fullName.toStdString(), Password.toStdString(), Role::Student);
        }
        catch (const WeakPassword &e)
        {
            return "Weak Password";
        }
        catch (const emptyField &e)
        {
            return "Field can't be empty";
        }
        catch (const alreadyExists &e)
        {
            return "Register Number already exists";
        }
        catch (const std::exception &e)
        {
            return QString::fromStdString(e.what());
        }

        return "";
    }

    Q_INVOKABLE void logoutFunc()
    {
        auth.logoutUser();
    }

    Q_INVOKABLE bool isDepartment() const
    {
        return auth.isUserLoggedIn() && auth.getCurrentRole() == Role::Department;
    }
};