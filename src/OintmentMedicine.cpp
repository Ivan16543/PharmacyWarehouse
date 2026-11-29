#include "../include/OintmentMedicine.h"
#include <iostream>

using namespace std;

OintmentMedicine::OintmentMedicine(const OintmentInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      viscosity(info.viscosity) {}

void OintmentMedicine::setViscosity(double v) { viscosity = v; }

bool OintmentMedicine::needsHeating() const {
    return viscosity > 50.0;
}

void OintmentMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [OINTMENT] Viscosity: " << viscosity << "%\n";
    if (needsHeating()) {
        cout << "  [ACTION] Viscosity > 50%. HEAT the ointment before use.\n";
    } else {
        cout << "  [OK] Can be used without heating.\n";
    }
}