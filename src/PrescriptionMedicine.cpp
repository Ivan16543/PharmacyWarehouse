#include "../include/PrescriptionMedicine.h"
#include <iostream>

using namespace std;

PrescriptionMedicine::PrescriptionMedicine(const PrescriptionInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      prescriptionNumber(info.prescNum), isStrictReporting(info.strict) {}

void PrescriptionMedicine::setPrescriptionNumber(string_view num) { prescriptionNumber = num; }
void PrescriptionMedicine::setStrictReporting(bool strict) { isStrictReporting = strict; }

void PrescriptionMedicine::printInfo() const {
    Medicine::printInfo(); 
    cout << "  [PRESCRIPTION] Number: " << prescriptionNumber 
         << ", Strict: " << (isStrictReporting ? "Yes" : "No") << "\n";
}