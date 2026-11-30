#include "../include/LiquidMedicine.h"
#include <iostream>
#include <cctype>

using namespace std;

LiquidMedicine::LiquidMedicine(const LiquidInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      usageType(info.usageType) {}

string LiquidMedicine::getType() const { return "Liquid Medicine"; }

string LiquidMedicine::getActionAdvice() const {
    return "Required equipment: " + calculateRequiredEquipment();
}

string LiquidMedicine::calculateRequiredEquipment() const {
    string lowerType = usageType;
    for (char& c : lowerType) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));

    if (lowerType == "injection" || lowerType == "укол") return "Syringe";
    if (lowerType == "iv drip" || lowerType == "капельница") return "IV bag / Drip system";
    if (lowerType == "spray" || lowerType == "спрей") return "None (Ready to use)";
    return "Unknown equipment";
}

void LiquidMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [LIQUID] Usage: " << usageType << "\n";
    cout << "  [ACTION] " << getActionAdvice() << "\n";
}