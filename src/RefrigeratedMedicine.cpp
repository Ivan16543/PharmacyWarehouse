#include "../include/RefrigeratedMedicine.h"
#include <iostream>

using namespace std;

RefrigeratedMedicine::RefrigeratedMedicine(const RefrigeratedInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      openingDate(info.openingDate), shelfLifeDays(info.shelfLifeDays) {}

string RefrigeratedMedicine::getType() const { return "Refrigerated Medicine"; }

string RefrigeratedMedicine::getActionAdvice() const {
    if (openingDate == "No" || openingDate.empty()) {
        return "Keep refrigerated. Not opened yet.";
    }
    // Sonar fix: разбиваем конкатенацию на части
    cout << "Refrigerated. Check expiration after opening: " << shelfLifeDays << " days.";
    return "Refrigerated. Check expiration after opening (" + to_string(shelfLifeDays) + " days).";
}

bool RefrigeratedMedicine::isUsableAfterOpening() const { return true; /* Упрощенно */ }

void RefrigeratedMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [REFRIGERATED] Opened: " << openingDate << "\n";
    cout << "  [ACTION] " << getActionAdvice() << "\n";
}