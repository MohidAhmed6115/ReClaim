#pragma once

// QT Imports
#include <QObject>
#include <QString>
#include <QVariant>
#include <QMap>

// C++ Imports
#include <stdexcept>

// Models Imports
#include "../models/Item.h"
#include "../models/Category.h"

// Core Imports
#include "../core/ItemManager.h"
#include "AuthenticationBridge.h"

class ItemManagerBridge : public QObject
{
    Q_OBJECT
private:
    ItemManager itemManager;
    Item item{};
    AuthenticationBridge &loginBridge;
    QVariantMap claimMap(const Claim &claim);

public:
    ItemManagerBridge(AuthenticationBridge &bridge) : loginBridge(bridge) {}

    Q_INVOKABLE QString reportFunc(
        QString itemName, int category, QString color, QString brand,
        QString model, QString location, QString incidenceDate,
        QString privateDescription, int reportType);

    Q_INVOKABLE QVariantMap currentReportMap();

    Q_INVOKABLE QVariantMap myReportFunc();

    Q_INVOKABLE QVariantMap nextReport();

    Q_INVOKABLE QVariantMap prevReport();

    Q_INVOKABLE void clearMyReport();

    Q_INVOKABLE bool changeStatusFunc(int itemID, int category, int status);

    Q_INVOKABLE QVariantList pendingReceipts();

    Q_INVOKABLE QVariantList activeReports();

    Q_INVOKABLE QVariantList potentialMatches(int foundReportID);
    Q_INVOKABLE bool createClaimFunc(int foundReportID, int lostReportID);
    Q_INVOKABLE QVariantMap getNextPendingClaim();
    Q_INVOKABLE bool reviewClaimFunc(int claimID, bool approved);
    Q_INVOKABLE QVariantList approvedClaims();
    Q_INVOKABLE QVariantList returnedClaims();
    Q_INVOKABLE bool confirmReturnFunc(int claimID);

};
