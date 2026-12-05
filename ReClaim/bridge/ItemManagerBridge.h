#pragma once
#include <QObject>
#include <QString>
#include <stdexcept>
#include "../core/ItemManager.h"
#include "../models/Item.h"
#include "../core/Authentication.h"
#include "../models/Category.h"


class ItemMnagerBridge: public QObject{
    Q_OBJECT
private:
    ItemManager itemManager;
    Item item;
    Authentication auth;

    int currentUserID = auth.getCurrentUserID(); 
public:

    ItemMnagerBridge() {}

    Q_INVOKABLE QString reportFunc(QString itemName, int category, QString color, QString brand, QString model, QString location, QString incidenceDate, QString privateDescription, int reportType) {
        
        if (itemName.isEmpty() || std::to_string(category).empty() || color.isEmpty() || brand.isEmpty() || model.isEmpty() || location.isEmpty() || privateDescription.isEmpty() || std::to_string(reportType).empty()) {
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

        
        itemManager.submitReport(item);
        return "";

    }

    Q_INVOKABLE QVariantMap myReportFunc() {
        
        

        return {

        }
    }
};
