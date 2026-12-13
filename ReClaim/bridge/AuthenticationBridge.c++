#include "AuthenticationBridge.h"

Q_INVOKABLE bool AuthenticationBridge::loginFunc(int regNo, QString password)
    {
        return auth.loginUser(regNo, password.toStdString());
    }

    int AuthenticationBridge::getCurrentUserID() const
    {
        return auth.getCurrentUserID();
    }

Q_INVOKABLE QString AuthenticationBridge::registrationFunc(int regNo, QString fullName, QString password,
                                                            QString contactNumber)
    {

        try
        {
            auth.registerUser(regNo, fullName.toStdString(), password.toStdString(), Role::Student,
                              contactNumber.trimmed().toStdString());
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

    QString AuthenticationBridge::contactNumberForUser(int internalID)
    {
        return QString::fromStdString(auth.getDepartmentContactNumber(internalID));
    }

    Q_INVOKABLE void AuthenticationBridge::logoutFunc()
    {
        auth.logoutUser();
    }

    Q_INVOKABLE bool AuthenticationBridge::isDepartment() const
    {
        return auth.isUserLoggedIn() && auth.getCurrentRole() == Role::Department;
    }
