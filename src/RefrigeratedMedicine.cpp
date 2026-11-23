#include "../include/RefrigeratedMedicine.h"
#include <iostream>

using namespace std;

RefrigeratedMedicine::RefrigeratedMedicine(string_view n, string_view m, string_view s,
                                   string_view exp, int p, string_view cat, double temp,
                                   int shelfLife)
    : Medicine(n, m, s, exp, p, cat, temp), shelfLifeAfterOpening(shelfLife) {}

void RefrigeratedMedicine::setShelfLifeAfterOpening(int days) { shelfLifeAfterOpening = days; }

void RefrigeratedMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [REFRIGERATED] Shelf life after opening: " << shelfLifeAfterOpening << " days\n";
}