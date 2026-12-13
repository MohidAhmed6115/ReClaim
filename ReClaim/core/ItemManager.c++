#include <stdexcept>

#include "ItemManager.h"

#include "../util/FileManager.h"
#include "../util/utils.h"

int ItemManager::generateLastReportInternalID()
{
    return ++lastReportInternalID;
}

int ItemManager::generateLastClaimInternalID() {
    return ++lastClaimInternalID;
}

bool ItemManager::hasCurrentReport() const
{
    return current != nullptr;
}

void ItemManager::setCurrent()
{
    current = nullptr;
    DList.clear();
}

void ItemManager::submitReport(Item item)
{
    const int categoryNumber = static_cast<int>(item.category);
    if (categoryNumber < 1 || categoryNumber > 8)
        throw std::runtime_error("Invalid Category");

    item.itemID = generateLastReportInternalID();

    std::time_t now = std::time(nullptr);
    std::tm *localTime = std::localtime(&now);

    char currentDate[11];
    std::strftime(currentDate, sizeof(currentDate), "%Y-%m-%d", localTime);
    item.reportDate = currentDate;

    saveLastReportInternalID(item.itemID);

    if (item.reportType == ReportType::Found)
        item.status = Status::PendingReceipt;
    else
        item.status = Status::Active;
    saveReport(item);

    Category &category = catArr[categoryNumber - 1];
    Item *savedItem;
    if (item.reportType == ReportType::Found)
        savedItem = category.foundItems.append(item);
    else
        savedItem = category.lostItems.append(item);

    binaryTree.insert(savedItem->itemID, savedItem);
}

void ItemManager::buildMyReports(int userID)
{

    clearMyReports();

    for (int i = 0; i < 8; i++)
    {

        const SingleNode<Item> *foundNode = catArr[i].foundItems.getHead();
        const SingleNode<Item> *lostNode = catArr[i].lostItems.getHead();

        while (foundNode != nullptr || lostNode != nullptr)
        {

            if (foundNode != nullptr)
            {

                if (foundNode->data.reporterID == userID)
                {

                    DList.append(foundNode->data);
                }
                foundNode = foundNode->next;
            }
            if (lostNode != nullptr)
            {

                if (lostNode->data.reporterID == userID)
                {
                    DList.append(lostNode->data);
                }
                lostNode = lostNode->next;
            }
        }
    }

    current = DList.getHead();
}

Item ItemManager::getCurrentReport() const
{
    return current->data;
}

void ItemManager::next()
{
    if (current != nullptr && current->next != nullptr)
    {
        current = current->next;
    }
    return;
}

void ItemManager::prev()
{
    if (current != nullptr && current->prev != nullptr)
    {
        current = current->prev;
    }
}

Item ItemManager::findReports(int itemID, CategoryType category, ReportType reportType)
{

    for (int i = 0; i < 8; i++)
    {

        if (static_cast<int>(category) - 1 == i)
        {

            const SingleNode<Item> *temp;

            if (reportType == ReportType::Found)
            {
                temp = catArr[i].foundItems.getHead();
            }
            else if (reportType == ReportType::Lost)
            {
                temp = catArr[i].lostItems.getHead();
            }
            else
            {
                throw std::runtime_error("Wrong Report Type");
            }

            while (temp != nullptr)
            {

                if (temp->data.itemID == itemID)
                {

                    return temp->data;
                }

                temp = temp->next;
            }

            throw std::runtime_error("Report Not Found");
        }
    }

    throw std::runtime_error("Invalid Category");
}

void ItemManager::changeStatus(int itemID, CategoryType category, Status status)
{

    for (int i = 0; i < 8; i++)
    {

        if (static_cast<int>(category) - 1 == i)
        {

            SingleNode<Item> *temp = catArr[i].foundItems.getHead();

            while (temp != nullptr)
            {

                if (temp->data.itemID == itemID)
                {
                    changeReportStatus(itemID, static_cast<int>(status));
                    temp->data.status = status;
                    return;
                }

                temp = temp->next;
            }

            throw std::runtime_error("Report Not Found");
        }
    }
}

void ItemManager::clearMyReports()
{
    current = nullptr;
    DList.clear();
}

void ItemManager::buildReportIndex()
{
    for (int i = 0; i < 8; i++)
    {
        SingleNode<Item> *foundNode = catArr[i].foundItems.getHead();
        SingleNode<Item> *lostNode = catArr[i].lostItems.getHead();

        while (foundNode != nullptr || lostNode != nullptr)
        {
            if (foundNode != nullptr)
            {
                binaryTree.insert(foundNode->data.itemID, &foundNode->data);
                foundNode = foundNode->next;
            }
            if (lostNode != nullptr)
            {
                binaryTree.insert(lostNode->data.itemID, &lostNode->data);
                lostNode = lostNode->next;
            }
        }
    }
}

void ItemManager::findPotentialMatches(int foundReportID,
                                       DynamicArray<MatchResult> &matches)
{
    Item *item = binaryTree.search(foundReportID);
    if (item == nullptr || item->reportType != ReportType::Found ||
        item->status != Status::Active)
        return;

    int category = static_cast<int>(item->category);
    if (category < 1 || category > 8)
        throw std::runtime_error("Invalid category");

    SingleNode<Item> *temp = catArr[category - 1].lostItems.getHead();

    while (temp != nullptr)
    {
        if (temp->data.status == Status::Active &&
            !hasOpenClaim(foundReportID, temp->data.itemID))
        {
            int availablePoints = 0;
            int earnedPoints = 0;

            if (!temp->data.itemName.empty() && !item->itemName.empty())
            {
                availablePoints += 30;
                if (toUpper(temp->data.itemName) == toUpper(item->itemName))
                    earnedPoints += 30;
            }

            if (!temp->data.color.empty() && !item->color.empty())
            {
                availablePoints += 15;
                if (toUpper(temp->data.color) == toUpper(item->color))
                    earnedPoints += 15;
            }

            if (!temp->data.brand.empty() && !item->brand.empty())
            {
                availablePoints += 20;
                if (toUpper(temp->data.brand) == toUpper(item->brand))
                    earnedPoints += 20;
            }

            if (!temp->data.model.empty() && !item->model.empty())
            {
                availablePoints += 35;
                if (toUpper(temp->data.model) == toUpper(item->model))
                    earnedPoints += 35;
            }

            if (earnedPoints > 0 && availablePoints > 0)
            {
                MatchResult result;
                result.reportID = temp->data.itemID;
                result.matchPercent = 100.0 * earnedPoints / availablePoints;
                matches.append(result);
            }
        }

        temp = temp->next;
    }
}

int ItemManager::findClaimIndex(int claimID) const
{
    for (int i = 0; i < claimArr.getSize(); i++)
    {
        if (claimArr[i].claimID == claimID)
            return i;
    }
    return -1;
}

bool ItemManager::hasOpenClaim(int foundReportID, int lostReportID) const
{
    for (int i = 0; i < claimArr.getSize(); i++)
    {
        const Claim &claim = claimArr[i];
        if (claim.foundReportID == foundReportID &&
            claim.lostReportID == lostReportID &&
            (claim.status == ClaimStatus::Pending || claim.status == ClaimStatus::Approved))
            return true;
    }
    return false;
}

bool ItemManager::createClaim(int foundReportID, int lostReportID)
{
    const Item *found = binaryTree.search(foundReportID);
    const Item *lost = binaryTree.search(lostReportID);
    if (found == nullptr || lost == nullptr ||
        found->reportType != ReportType::Found || lost->reportType != ReportType::Lost ||
        found->status != Status::Active || lost->status != Status::Active ||
        found->category != lost->category || hasOpenClaim(foundReportID, lostReportID))
        return false;

    Claim claim;
    claim.claimID = generateLastClaimInternalID();
    claim.foundReportID = foundReportID;
    claim.lostReportID = lostReportID;
    claim.claimantID = lost->reporterID;
    claim.status = ClaimStatus::Pending;

    saveLastClaimInternalID(claim.claimID);
    saveClaims(claim);
    claimArr.append(claim);
    claims.enQueue(claim);
    return true;
}

bool ItemManager::getNextPendingClaim(Claim &claim)
{
    if (claims.getSize() == 0)
        return false;

    int index = findClaimIndex(claims.peekFront().claimID);
    if (index < 0 || claimArr[index].status != ClaimStatus::Pending)
        return false;

    claim = claimArr[index];
    return true;
}

bool ItemManager::reviewClaim(int claimID, bool approved)
{
    if (claims.getSize() == 0 || claims.peekFront().claimID != claimID)
        return false;

    int index = findClaimIndex(claimID);
    if (index < 0 || claimArr[index].status != ClaimStatus::Pending)
        return false;

    Claim &claim = claimArr[index];
    if (approved)
    {
        const Item *found = binaryTree.search(claim.foundReportID);
        const Item *lost = binaryTree.search(claim.lostReportID);
        if (found == nullptr || lost == nullptr ||
            found->status != Status::Active || lost->status != Status::Active)
            return false;

        for (int i = 0; i < claimArr.getSize(); i++)
        {
            const Claim &other = claimArr[i];
            if (other.status == ClaimStatus::Approved &&
                (other.foundReportID == claim.foundReportID || other.lostReportID == claim.lostReportID))
                return false;
        }
    }

    ClaimStatus newStatus = approved ? ClaimStatus::Approved : ClaimStatus::Rejected;
    updateClaimStatus(claimID, newStatus);
    claim.status = newStatus;
    claims.deQueue();
    return true;
}

void ItemManager::getApprovedClaims(DynamicArray<Claim> &approvedClaims) const
{
    for (int i = 0; i < claimArr.getSize(); i++)
    {
        if (claimArr[i].status == ClaimStatus::Approved)
            approvedClaims.append(claimArr[i]);
    }
}

bool ItemManager::getClaimReports(const Claim &claim, Item &found, Item &lost)
{
    const Item *foundReport = binaryTree.search(claim.foundReportID);
    const Item *lostReport = binaryTree.search(claim.lostReportID);
    if (foundReport == nullptr || lostReport == nullptr)
        return false;

    found = *foundReport;
    lost = *lostReport;
    return true;
}

bool ItemManager::confirmReturn(int claimID)
{
    int index = findClaimIndex(claimID);
    if (index < 0)
        return false;

    Claim &claim = claimArr[index];
    if (claim.status == ClaimStatus::Returned)
        return true;
    if (claim.status != ClaimStatus::Approved)
        return false;

    Item *found = binaryTree.search(claim.foundReportID);
    Item *lost = binaryTree.search(claim.lostReportID);
    if (found == nullptr || lost == nullptr ||
        found->reportType != ReportType::Found || lost->reportType != ReportType::Lost)
        return false;

    if (found->status == Status::Active && lost->status == Status::Active)
    {
        markReportsRecovered(claim.foundReportID, claim.lostReportID);
        found->status = Status::Recovered;
        lost->status = Status::Recovered;
    }
    else if (found->status != Status::Recovered || lost->status != Status::Recovered)
    {
        return false;
    }

    // A retry also works if the reports were saved before saving the claim failed.
    updateClaimStatus(claimID, ClaimStatus::Returned);
    claim.status = ClaimStatus::Returned;
    return true;
}
