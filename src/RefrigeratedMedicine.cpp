#include "../include/RefrigeratedMedicine.h"
#include <iostream>

using namespace std;

RefrigeratedMedicine::RefrigeratedMedicine(const RefrigeratedInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      shelfLifeAfterOpening(info.shelfLife) {}

void RefrigeratedMedicine::setShelfLifeAfterOpening(int days) { shelfLifeAfterOpening = days; }

void RefrigeratedMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [REFRIGERATED] Shelf life after opening: " << shelfLifeAfterOpening << " days\n";
}