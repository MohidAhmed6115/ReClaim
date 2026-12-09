#pragma once
#include <ctime>

// Structures Imports
#include "../structures/SinglyLinkedList.h"
#include "../structures/DoubleLinkedList.h"

// Model Imports
#include "../models/Item.h"
#include "../models/Category.h"

// Util Imports
#include "../util/FileManager.h"

// Core Imports
#include "Authentication.h"

class ItemManager
{
private:
    Authentication auth;
    DoubleLinkedList<Item> DList;
    DoubleNode<Item> *current;

    int lastInternalID;

    int generateLastInternalID()
    {
        return ++lastInternalID;
    }

public:
    Category catArr[8];
    ItemManager() : lastInternalID(loadLastReportInternalID())
    {
        loadReport(catArr);
    }

    bool hasCurrentReport() const
    {
        return current != nullptr;
    }

    void setCurrent()
    {
        current = nullptr;
        DList.clear();
    }

    void submitReport(Item item)
    {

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

    void buildMyReports(int userID)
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

    Item getCurrentReport() const
    {
        return current->data;
    }

    void next()
    {
        if (current != nullptr && current->next != nullptr)
        {
            current = current->next;
        }
        return;
    }

    void prev()
    {
        if (current != nullptr && current->prev != nullptr)
        {
            current = current->prev;
        }
    }

    Item findReports(int itemID, CategoryType category, ReportType reportType)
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
    }

    void changeStatus(int itemID, CategoryType category, Status status)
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

    void clearMyReports()
    {
        current = nullptr;
        DList.clear();
    }
};
