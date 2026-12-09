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
    Item item{};
    AuthenticationBridge &loginBridge;

public:
    ItemMnagerBridge(AuthenticationBridge &bridge) : loginBridge(bridge) {}

    Q_INVOKABLE QString reportFunc(
        QString itemName, int category, QString color, QString brand,
        QString model, QString location, QString incidenceDate,
        QString privateDescription, int reportType)
    {
        if (itemName.isEmpty() || color.isEmpty() || location.isEmpty() || incidenceDate.isEmpty() || privateDescription.isEmpty())
        {
            return "Required fields can't be empty";
        }

        if (category < 1 || category > 8)
        {
            return "Select a valid category";
        }

        if (reportType != 1 && reportType != 2)
        {
            return "Invalid report type";
        }

        Item report{};
        report.itemName = itemName.toStdString();
        report.color = color.toStdString();
        report.brand = brand.toStdString();
        report.model = model.toStdString();
        report.location = location.toStdString();
        report.incidentDate = incidenceDate.toStdString();
        report.privateDescription = privateDescription.toStdString();
        report.category = static_cast<CategoryType>(category);
        report.reportType = static_cast<ReportType>(reportType);
        report.reporterID = loginBridge.getCurrentUserID();

        if (report.reportType == ReportType::Found)
        {
            report.status = Status::PendingReceipt;
        }
        else
        {
            report.status = Status::Active;
        }

        itemManager.submitReport(report);
        return "";
    }

    Q_INVOKABLE QVariantMap currentReportMap()
    {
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
            status = "Unkown";
            break;
        }

        return {
            {"itemName", itemName},
            {"reportType", reportType},
            {"reportDate", date},
            {"status", status}};
    }

    Q_INVOKABLE QVariantMap myReportFunc()
    {

        itemManager.buildMyReports(loginBridge.getCurrentUserID());
        return currentReportMap();
    }

    Q_INVOKABLE QVariantMap nextReport()
    {
        itemManager.next();
        return currentReportMap();
    }

    Q_INVOKABLE QVariantMap prevReport()
    {
        itemManager.prev();
        return currentReportMap();
    }

    Q_INVOKABLE void clearMyReport()
    {
        itemManager.clearMyReports();
    }

    Q_INVOKABLE bool changeStatusFunc(int itemID, int category, int status)
    {
        if (!loginBridge.isDepartment())
        {
            qWarning() << "Receipt confirmation rejected: department role required";
            return false;
        }

        try
        {
            itemManager.changeStatus(itemID,
                                     static_cast<CategoryType>(category),
                                     static_cast<Status>(status));
            return true;
        }
        catch (const std::exception &e)
        {
            qWarning() << "Could not update report" << itemID << e.what();
            return false;
        }
    }

    Q_INVOKABLE QVariantList pendingReceipts()
    {
        QVariantList pendingReceiptReports;
        for (int i = 0; i < 8; i++)
        {

            const SingleNode<Item> *temp = itemManager.catArr[i].foundItems.getHead();

            while (temp != nullptr)
            {
                if (temp->data.status == Status::PendingReceipt)
                {

                    QVariantMap row;
                    row["itemName"] = QString::fromStdString(temp->data.itemName);
                    row["reportID"] = temp->data.itemID;
                    row["location"] = QString::fromStdString(temp->data.location);
                    row["reportedDate"] = QString::fromStdString(temp->data.reportDate);
                    row["itemColor"] = QString::fromStdString(temp->data.color);
                    row["brand"] = QString::fromStdString(temp->data.brand);
                    row["model"] = QString::fromStdString(temp->data.model);
                    row["category"] = static_cast<int>(temp->data.category);
                    pendingReceiptReports.append(row);
                }
                temp = temp->next;
            }
        }

        return pendingReceiptReports;
    }

    Q_INVOKABLE QVariantList activeReports()
    {
        QVariantList pendingReceiptReports;
        for (int i = 0; i < 8; i++)
        {

            const SingleNode<Item> *temp = itemManager.catArr[i].foundItems.getHead();

            while (temp != nullptr)
            {
                if (temp->data.status == Status::Active)
                {

                    QVariantMap row;
                    row["itemName"] = QString::fromStdString(temp->data.itemName);
                    row["reportID"] = temp->data.itemID;
                    row["location"] = QString::fromStdString(temp->data.location);
                    row["reportedDate"] = QString::fromStdString(temp->data.reportDate);
                    row["itemColor"] = QString::fromStdString(temp->data.color);
                    row["brand"] = QString::fromStdString(temp->data.brand);
                    row["model"] = QString::fromStdString(temp->data.model);
                    row["category"] = static_cast<int>(temp->data.category);
                    pendingReceiptReports.append(row);
                }
                temp = temp->next;
            }
        }

        return pendingReceiptReports;
    }
};
