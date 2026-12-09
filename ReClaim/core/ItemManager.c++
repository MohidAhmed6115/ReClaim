#include "./core/ItemManager.h"
#include <stdexcept>
#include "../util/FileManager.h"

void ItemManager::buildReportIndex(){
    for (int i = 0; i < 8; i++)
    {
        SingleNode<Item> *foundNode = catArr[i].foundItems.getHead();
        SingleNode<Item> *lostNode = catArr[i].lostItems.getHead();
        catArr[i].lostItems.getHead();

        while (foundNode != nullptr || lostNode != nullptr)
        {
            if (foundNode != nullptr)
            {
                binaryTree->insert(foundNode->data.itemID, &foundNode->data);
                foundNode = foundNode->next;
            }
            if (lostNode != nullptr)
            {
                binaryTree->insert(lostNode->data.itemID, &lostNode->data);
                lostNode = lostNode->next;
            }
        }
    }
}

int ItemManager::generateLastInternalID(){
    return ++lastInternalID;
}

bool ItemManager::hasCurrentReport() const{
    return current != nullptr;
}

void ItemManager::setCurrent(){
    current = nullptr;
    DList.clear();
}

void ItemManager::submitReport(Item item){

    item.itemID = generateLastInternalID();

    std::time_t now = std::time(nullptr);
    std::tm *localTime = std::localtime(&now);

    char currentDate[11];
    std::strftime(currentDate, sizeof(currentDate), "%Y-%m-%d", localTime);
    item.reportDate = currentDate;

    saveLastReportInternalID(item.itemID);

    const int categoryNumber = static_cast<int>(item.category);

    if (categoryNumber < 1 || categoryNumber > 8)
        throw std::runtime_error("Invalid Category");

    if (item.reportType == ReportType::Found)
    {
        catArr[categoryNumber - 1].foundItems.append(item);
        item.status = Status::PendingReceipt;
    }
    else
    {
        catArr[categoryNumber - 1].lostItems.append(item);
        item.status = Status::Active;
    }
    saveReport(item);
}

void ItemManager::buildMyReports(int userID){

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

Item ItemManager::getCurrentReport() const{
    return current->data;
}

void ItemManager::next(){
    if (current != nullptr && current->next != nullptr)
    {
        current = current->next;
    }
    return;
}

void ItemManager::prev(){
    if (current != nullptr && current->prev != nullptr)
    {
        current = current->prev;
    }
}

Item ItemManager::findReports(int itemID, CategoryType category, ReportType reportType){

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
}

void ItemManager::changeStatus(int itemID, CategoryType category, Status status){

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

void ItemManager::clearMyReports(){
    current = nullptr;
    DList.clear();
}