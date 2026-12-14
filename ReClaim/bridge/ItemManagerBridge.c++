#include "ItemManagerBridge.h"
#include <QDebug>
/**
 * @brief Validates report details from QML and submits the report.
 * @param itemName Name of the lost or found item.
 * @param category Category ID from 1 to 8.
 * @param color Color of the item.
 * @param brand Optional brand.
 * @param model Optional model.
 * @param location Where the item was lost or found.
 * @param incidenceDate Date the item was lost or found.
 * @param privateDescription Details used by the department to verify a match.
 * @param reportType Numeric report type, 1 for lost or 2 for found.
 * @return An empty string on success, or a validation message for QML.
 * @throws std::runtime_error If saving the report fails.
 */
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
/**
 * @brief Converts the selected report into fields for My Reports.
 * @return A map with the item name, report type, report date, and status,
 *         or an empty map if no report is selected.
 */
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
/**
 * @brief Builds the signed-in user's My Reports list and selects its first report.
 * @return The first report's display fields, or an empty map if the list is empty.
 */
    Q_INVOKABLE QVariantMap ItemManagerBridge::myReportFunc()
    {

        itemManager.buildMyReports(loginBridge.getCurrentUserID());
        return currentReportMap();
    }
/**
 * @brief Moves to the next report when one is available.
 * @return The resulting selection's display fields, or an empty map if there is no selection.
 */

    Q_INVOKABLE QVariantMap ItemManagerBridge::nextReport()
    {
        itemManager.next();
        return currentReportMap();
    }
/**
 * @brief Moves to the previous report when one is available.
 * @return The resulting selection's display fields, or an empty map if there is no selection.
 */
    Q_INVOKABLE QVariantMap ItemManagerBridge::prevReport()
    {
        itemManager.prev();
        return currentReportMap();
    }
/** @brief Clears the cached My Reports list and resets its selection. */
    Q_INVOKABLE void ItemManagerBridge::clearMyReport()
    {
        itemManager.clearMyReports();
    }
/**
 * @brief Applies a found report's status change for a department user.
 * @param itemID ID of the found report.
 * @param category Numeric category ID for the report.
 * @param status Numeric status value to apply.
 * @pre category and status are valid enum values.
 * @return true if the update completes, or false if access is denied or an error occurs.
 */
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
/**
 * @brief Collects found reports awaiting receipt from all eight categories.
 * @return A list of display rows for the Pending Receipts screen.
 */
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
/**
 * @brief Collects active found reports from all eight categories.
 * @return A list of display rows for the In Custody screen.
 */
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
/**
 * @brief Gets candidate lost-report matches for a department user.
 * @param foundReportID ID of the selected found report.
 * @return A list of lost report IDs and match percentages. The list is empty
 *         if no matches are available, access is denied, or the search fails.
 */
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
/**
 * @brief Converts a claim and its linked report details into a display row.
 * @param claim Claim to convert.
 * @return A map containing the claim, report, and claimant IDs, plus the
 *         report names and private descriptions when both reports are found.
 */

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
/**
 * @brief Requests a new pending claim for the department.
 * @param foundReportID ID of the found report in custody.
 * @param lostReportID ID of the selected lost report.
 * @return true if the claim is created, or false if the request fails.
 */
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
/**
 * @brief Reads the oldest pending claim for department review while leaving it in the queue.
 * @return A map for the front claim, or an empty map if it is unavailable
 *         or access is denied.
 */
QVariantMap ItemManagerBridge::getNextPendingClaim()
{
    Claim claim;
    if (loginBridge.isDepartment() && itemManager.getNextPendingClaim(claim))
        return claimMap(claim);

    return QVariantMap();
}
/**
 * @brief Submits the department's decision for a pending claim.
 * @param claimID ID of the claim at the front of the review queue.
 * @param approved true to approve the claim, false to reject it.
 * @return true if the decision is saved, or false if the request fails.
 */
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
/**
 * @brief Collects approved claims awaiting handover for the department.
 * @return A list of approved claim rows, including the claimant's contact
 *         number when available. The list is empty if access is denied.
 */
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

/**
 * @brief Builds department history rows for claims with a confirmed return.
 * @return Returned claims with their linked report details. Access requires
 *         a department session.
 */
QVariantList ItemManagerBridge::returnedClaims()
{
    QVariantList rows;
    if (!loginBridge.isDepartment())
        return rows;

    DynamicArray<Claim> claims;
    itemManager.getClaimsByStatus(ClaimStatus::Returned, claims);
    for (int i = 0; i < claims.getSize(); i++)
        rows.append(claimMap(claims[i]));

    return rows;
}
/**
 * @brief Confirms that the department handed the item back to the claimant.
 * @param claimID ID of the claim being returned.
 * @return true if the return is recorded or was already recorded,
 *         or false if the request fails.
 */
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
