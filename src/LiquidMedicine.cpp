#include "../include/LiquidMedicine.h"
#include <iostream>

using namespace std;

LiquidMedicine::LiquidMedicine(const LiquidInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      needsEquipment(info.needsEquipment) {}

void LiquidMedicine::setNeedsEquipment(bool needs) { needsEquipment = needs; }

string LiquidMedicine::getUsageType() const {
    if (needsEquipment) return "Injection / IV Drip (Need equipment)";
    return "Spray / Drops (Ready to use)";
}

void LiquidMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [LIQUID] Usage type: " << getUsageType() << "\n";
}