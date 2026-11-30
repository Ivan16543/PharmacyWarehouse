#include "../include/LiquidMedicine.h"
#include <iostream>
#include <algorithm> 
#include <cctype>    

using namespace std;

LiquidMedicine::LiquidMedicine(const LiquidInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      usageType(info.usageType) {}

void LiquidMedicine::setUsageType(string_view type) { usageType = type; }

string LiquidMedicine::getEquipment() const {
    string lowerType = usageType;
    transform(lowerType.begin(), lowerType.end(), lowerType.begin(),
              [](unsigned char c) { return tolower(c); });

    if (lowerType == "injection" || lowerType == "укол") {
        return "Syringe";
    } else if (lowerType == "iv drip" || lowerType == "капельница") {
        return "IV bag / Drip system";
    } else if (lowerType == "spray" || lowerType == "спрей") {
        return "None (Ready to use)";
    }
    return "Unknown equipment";
}

string LiquidMedicine::getUsageTypeName() const {
    return usageType;
}

void LiquidMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [LIQUID] Usage: " << getUsageTypeName() << "\n";
    cout << "  [LIQUID] Required equipment: " << getEquipment() << "\n";
}