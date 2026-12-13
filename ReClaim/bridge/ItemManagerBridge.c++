#include "ItemManagerBridge.h"
#include <QDebug>

    Q_INVOKABLE QString ItemManagerBridge::reportFunc(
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

    Q_INVOKABLE QVariantMap ItemManagerBridge::currentReportMap()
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

    Q_INVOKABLE QVariantMap ItemManagerBridge::myReportFunc()
    {

        itemManager.buildMyReports(loginBridge.getCurrentUserID());
        return currentReportMap();
    }

    Q_INVOKABLE QVariantMap ItemManagerBridge::nextReport()
    {
        itemManager.next();
        return currentReportMap();
    }

    Q_INVOKABLE QVariantMap ItemManagerBridge::prevReport()
    {
        itemManager.prev();
        return currentReportMap();
    }

    Q_INVOKABLE void ItemManagerBridge::clearMyReport()
    {
        itemManager.clearMyReports();
    }

    Q_INVOKABLE bool ItemManagerBridge::changeStatusFunc(int itemID, int category, int status)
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

    Q_INVOKABLE QVariantList ItemManagerBridge::pendingReceipts()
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

    Q_INVOKABLE QVariantList ItemManagerBridge::activeReports()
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

    Q_INVOKABLE QVariantList ItemManagerBridge::potentialMatches(int foundReportID){
        
        QVariantList rows;

        if (!loginBridge.isDepartment())
            return rows;

        DynamicArray<MatchResult> matches;

        try {
            itemManager.findPotentialMatches(foundReportID, matches);
        }
        catch (const std::exception &e){
            qWarning() << "Could not find matches for report" << foundReportID << e.what();
            return rows;
        }
        for (int i = 0; i < matches.getSize(); i++) {
            QVariantMap row;
            row["reportID"] = matches[i].reportID;
            row["matchPercent"] = matches[i]. matchPercent;
            rows.append(row);
        }

        return rows;

    }

QVariantMap ItemManagerBridge::claimMap(const Claim &claim)
{
    QVariantMap row;
    row["claimID"] = claim.claimID;
    row["foundReportID"] = claim.foundReportID;
    row["lostReportID"] = claim.lostReportID;
    row["claimantID"] = claim.claimantID;
    row["foundName"] = QString();
    row["lostName"] = QString();
    row["foundDescription"] = QString();
    row["lostDescription"] = QString();

    Item found;
    Item lost;
    if (itemManager.getClaimReports(claim, found, lost))
    {
        row["foundName"] = QString::fromStdString(found.itemName);
        row["lostName"] = QString::fromStdString(lost.itemName);
        row["foundDescription"] = QString::fromStdString(found.privateDescription);
        row["lostDescription"] = QString::fromStdString(lost.privateDescription);
    }

    return row;
}

bool ItemManagerBridge::createClaimFunc(int foundReportID, int lostReportID)
{
    if (!loginBridge.isDepartment())
        return false;

    try
    {
        return itemManager.createClaim(foundReportID, lostReportID);
    }
    catch (const std::exception &e)
    {
        qWarning() << "Could not create claim:" << e.what();
        return false;
    }
}

QVariantMap ItemManagerBridge::getNextPendingClaim()
{
    Claim claim;
    if (loginBridge.isDepartment() && itemManager.getNextPendingClaim(claim))
        return claimMap(claim);

    return QVariantMap();
}

bool ItemManagerBridge::reviewClaimFunc(int claimID, bool approved)
{
    if (!loginBridge.isDepartment())
        return false;

    try
    {
        return itemManager.reviewClaim(claimID, approved);
    }
    catch (const std::exception &e)
    {
        qWarning() << "Could not review claim" << claimID << e.what();
        return false;
    }
}

QVariantList ItemManagerBridge::approvedClaims()
{
    QVariantList rows;
    if (!loginBridge.isDepartment())
        return rows;

    DynamicArray<Claim> claims;
    itemManager.getApprovedClaims(claims);
    for (int i = 0; i < claims.getSize(); i++)
    {
        QVariantMap row = claimMap(claims[i]);
        row["contactNumber"] = loginBridge.contactNumberForUser(claims[i].claimantID);
        rows.append(row);
    }

    return rows;
}

bool ItemManagerBridge::confirmReturnFunc(int claimID)
{
    if (!loginBridge.isDepartment())
        return false;

    try
    {
        return itemManager.confirmReturn(claimID);
    }
    catch (const std::exception &e)
    {
        qWarning() << "Could not confirm return for claim" << claimID << e.what();
        return false;
    }
}
