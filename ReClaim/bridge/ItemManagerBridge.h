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
#include "../core/Authentication.h"

class ItemMnagerBridge : public QObject
{
    Q_OBJECT
private:
    ItemManager itemManager;
    Item item;
    AuthenticationBridge &loginBridge;

public:
    ItemMnagerBridge(AuthenticationBridge &bridge) : loginBridge(bridge) {}

    Q_INVOKABLE QString reportFunc(QString itemName, int category, QString color, QString brand, QString model, QString location, QString incidenceDate, QString privateDescription, int reportType)
    {

        if (itemName.isEmpty() || std::to_string(category).empty() || color.isEmpty() || brand.isEmpty() || model.isEmpty() || location.isEmpty() || privateDescription.isEmpty() || std::to_string(reportType).empty())
        {
            return "Field Can't be empty";
        }

        item.itemName = itemName.toStdString();
        item.color = color.toStdString();
        item.brand = brand.toStdString();
        item.model = model.toStdString();
        item.location = location.toStdString();
        item.incidentDate = incidenceDate.toStdString();
        item.privateDescription = privateDescription.toStdString();
        item.category = static_cast<CategoryType>(category);
        item.reportType = static_cast<ReportType>(reportType);

        item.reporterID = loginBridge.getCurrentUserID();
        itemManager.submitReport(item);
        return "";
    }

    Q_INVOKABLE QVariantMap myReportFunc()
    {

        itemManager.buildMyReports(loginBridge.getCurrentUserID());

        if (!itemManager.hasCurrentReport())
            return {};

        item = itemManager.getCurrentReport();

        QString itemName = QString::fromStdString(item.itemName);
        QString date = QString::fromStdString(item.reportDate);
        QString reportType;
        QString status;

        item.reportType == ReportType::Found ? reportType = "Found" : reportType = "Lost";

        switch (item.status)
        {
        case Status::Active:
            status = "Active";
            break;
        case Status::Cancelled:
            status = "Cancelled";
            break;
        case Status::PendingReceipt:
            status = "Pending Receipt";
            break;
        case Status::Recovered:
            status = "Recovered";
            break;
        default:
            throw std::runtime_error("Invalid Status");
        }

        return {
            {"itemName", itemName},
            {"reportType", reportType},
            {"reportDate", date},
            {"status", status}};
    }
};
