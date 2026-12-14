#include <stdexcept>

#include "ItemManager.h"

#include "../util/FileManager.h"
#include "../util/utils.h"

/**
 * @brief It takes last report id and post-increment it to get a newer ID
 * @return It return the post-incremented ID
 */
int ItemManager::generateLastReportInternalID()
{
    return ++lastReportInternalID;
}
/**
 * @brief It takes last claim id and post-increment it to get a newer ID
 * @return It return the post-incremented ID
 */
int ItemManager::generateLastClaimInternalID()
{
    return ++lastClaimInternalID;
}

/**
 * @brief It checks the current for My reports module isn't nullptr
 * @return It returns true if curent report isn't null or false if current report is null
 */
bool ItemManager::hasCurrentReport() const
{
    return current != nullptr;
}

/**
 * @brief It saves the report in a singleLinkedList according to it's ReportType in a corresponding category index of an array
 * @param item gets the item as the param which is an object Item struct in models
 */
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
/**
 * @brief It filters the reports according to a user ID and also make sure that user always start from the first Report therefore assigning the current the head of     Double Linked List
 * @param userID takes userID (Internal ID) for filtering the reports
 */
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

/**
 * @brief This function returns the current report and make sure nobody can make change inside this function
 * @return It returns the data (DoubleNode (User-Defined data type))
 */
Item ItemManager::getCurrentReport() const
{
    return current->data;
}
/**
 * @brief Move the current to next report and also have check to make sure that next isn't a nullptr
 */
void ItemManager::next()
{
    if (current != nullptr && current->next != nullptr)
    {
        current = current->next;
    }
    return;
}
/**
 * @brief Move the current to previous report and also have check to make sure that previous isn't a nullptr
 */
void ItemManager::prev()
{
    if (current != nullptr && current->prev != nullptr)
    {
        current = current->prev;
    }
}

/**
 * @brief Finds a report by ID, category and Report Type it's now depreciated but a proof reading is still required that there is function calling
 * @param itemID get's the internal ID of the item so that we can access the propert item
 * @param category get's the category of the item so we don't have to go through each linkedlist inside an array
 * @param reportType get's the reportType (Lost or Found) so that we don't have go through both linkedList of any category
 */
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

/**
 * @brief Change a status of report by ID, category and Report Type to reduce the time complexity
 * @param itemID get's the internal ID of the item so that we can access the propert item
 * @param category get's the category of the item so we don't have to go through each linkedlist inside an array
 * @param reportType get's the reportType (Lost or Found) so that we don't have go through both linkedList of any category
 */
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
/**
 * @brief It resets the current to the head of the list and also clear the Double Linked List so that another can't be able to access other user report
 */
void ItemManager::clearMyReports()
{
    current = nullptr;
    DList.clear();
}

/**
 * @brief It inserts the report into a binary Tree but only includes the itemID and pointer to the data
 * @pre The report lists are loaded and the BST is empty.
 * @throws std::runtime_error If two reports have the same ID.
 */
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
/**
 * @brief Scores active lost reports in the same category as a found report in custody.
 * @param foundReportID ID of the found report to match.
 * @param[in,out] matches Array to which scored candidates are appended.
 * @throws std::runtime_error If the found report has an invalid category.
 */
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
/**
 * @brief Searches the claim array for a claim ID.
 * @param claimID ID of the claim to find.
 * @return The claim's zero-based array index, or -1 if it is missing.
 */
int ItemManager::findClaimIndex(int claimID) const
{
    for (int i = 0; i < claimArr.getSize(); i++)
    {
        if (claimArr[i].claimID == claimID)
            return i;
    }
    return -1;
}
/**
 * @brief Checks whether a report pair already has a pending or approved claim.
 * @param foundReportID ID of the found report.
 * @param lostReportID ID of the lost report.
 * @return true if an open claim exists for that pair.
 */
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
/**
 * @brief Saves and queues a pending claim for an active found and lost report pair.
 * @param foundReportID ID of the found report in custody.
 * @param lostReportID ID of the lost report in the same category.
 * @return true if created, or false if the pair is invalid or already has an open claim.
 * @throws std::runtime_error If saving the claim or its ID counter fails.
 */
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
/**
 * @brief Reads the oldest pending claim while leaving it in the queue.
 * @param[out] claim Receives the claim when one is available.
 * @return true if a pending claim was copied.
 */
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
/**
 * @brief Saves a decision for the front claim, then removes it from the queue.
 * @param claimID ID of the pending claim under review.
 * @param approved true to approve the claim, false to reject it.
 * @return true if the decision is saved, or false if validation fails.
 * @throws std::runtime_error If saving the decision fails.
 */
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
/**
 * @brief Collects approved claims awaiting handover.
 * @param[in,out] approvedClaims Array to which approved claims are appended.
 */

void ItemManager::getApprovedClaims(DynamicArray<Claim> &approvedClaims) const
{
    getClaimsByStatus(ClaimStatus::Approved, approvedClaims);
}

/**
 * @brief Collects claims with the requested status from the claim history.
 * @param status Status to match.
 * @param[in,out] matchingClaims Array to which matching claims are appended.
 */
void ItemManager::getClaimsByStatus(ClaimStatus status, DynamicArray<Claim> &matchingClaims) const
{
    for (int i = 0; i < claimArr.getSize(); i++)
    {
        if (claimArr[i].status == status)
            matchingClaims.append(claimArr[i]);
    }
}
/**
 * @brief Looks up the found and lost reports linked to a claim.
 * @param claim Claim containing the two report IDs.
 * @param[out] found Receives a copy of the found report when both lookups succeed.
 * @param[out] lost Receives a copy of the lost report when both lookups succeed.
 * @return true if both reports were found.
 */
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
/**
 * @brief Records the handover and marks both reports as recovered.
 * @param claimID ID of the claim to mark as returned.
 * @return true if the return succeeds or was already recorded.
 * @throws std::runtime_error If saving a report or claim status fails.
 */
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
