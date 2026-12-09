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

    Q_INVOKABLE bool loginFunc(int regNo, QString password);

    int getCurrentUserID() const;

    Q_INVOKABLE QString registrationFunc(int regNo, QString fullName, QString Password);

    Q_INVOKABLE void logoutFunc();

    Q_INVOKABLE bool isDepartment() const;
};