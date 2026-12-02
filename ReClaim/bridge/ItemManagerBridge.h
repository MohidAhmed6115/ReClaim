#pragma once
#include <QObject>
#include <QString>
#include "../core/ItemManager.h"
#include "../models/Item.h"

class ItemMnagerBridge: public QObject{
    Q_OBJECT
private:
    ItemManager itemManager;
    Item item;

public:
    Q_INVOKABLE bool reportFunc(QString itemName, int category, QString color, QString brand, QString model, QString location, QString incidenceDate, QString privateDescription, QString reportDate, int reportType) {
        
        item.itemName = itemName.toStdString();
        item.color = color.toStdString();
        item.brand = brand.toStdString();
        item.model = model.toStdString();
        item.location = location.toStdString();
        item.incidentDate = incidenceDate.toStdString();
        item.privateDescription = privateDescription.toStdString();
        item.reportDate = reportDate.toStdString();
        item.category = static_cast<CategoryType>(category);
        item.reportType = static_cast<ReportType>(reportType);
        itemManager.submitReport(item);

    }
};
