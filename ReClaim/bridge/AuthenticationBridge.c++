#include "AuthenticationBridge.h"
/**
 * @brief Checks the login credentials supplied by QML.
 * @param regNo Registration number entered by the user.
 * @param password Password entered by the user.
 * @return true if a new session starts successfully.
 */

Q_INVOKABLE bool AuthenticationBridge::loginFunc(int regNo, QString password)
    {
        return auth.loginUser(regNo, password.toStdString());
    }

    int AuthenticationBridge::getCurrentUserID() const
    {
        return auth.getCurrentUserID();
    }
/**
 * @brief Registers a student account using the details supplied by QML.
 * @param regNo Registration number for the new account.
 * @param fullName User's full name.
 * @param password Password to validate and hash.
 * @param contactNumber Optional phone number, trimmed before registration.
 * @return An empty string on success, or an error message for QML.
 */

Q_INVOKABLE QString AuthenticationBridge::registrationFunc(int regNo, QString fullName, QString password,QString contactNumber)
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
/**
 * @brief Looks up a user's contact number for a signed-in department user.
 * @param internalID Internal ID of the user whose number is requested.
 * @return The contact number, or an empty string if access is denied,
 *         the user is missing, or no number is stored.
 */
    QString AuthenticationBridge::contactNumberForUser(int internalID)
    {
        return QString::fromStdString(auth.getDepartmentContactNumber(internalID));
    }
/** @brief Ends the current user's session. */
    Q_INVOKABLE void AuthenticationBridge::logoutFunc()
    {
        auth.logoutUser();
    }
/**
 * @brief Checks whether the signed-in user has the Department role.
 * @return true if a department user is currently signed in.
 */
    Q_INVOKABLE bool AuthenticationBridge::isDepartment() const
    {
        return auth.isUserLoggedIn() && auth.getCurrentRole() == Role::Department;
    }
