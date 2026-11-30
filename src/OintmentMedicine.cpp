#include "../include/OintmentMedicine.h"
#include <iostream>

using namespace std;

OintmentMedicine::OintmentMedicine(const OintmentInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      viscosity(info.viscosity) {}

string OintmentMedicine::getType() const { return "Ointment Medicine"; }

string OintmentMedicine::getActionAdvice() const {
    return needsHeating() ? "Heat the ointment before use (viscosity > 50%)." : "Ready to use.";
}

bool OintmentMedicine::needsHeating() const { return viscosity > 50.0; }

void OintmentMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [OINTMENT] Viscosity: " << viscosity << "%\n";
    cout << "  [ACTION] " << getActionAdvice() << "\n";
}