#include "../include/PrescriptionMedicine.h"
#include <iostream>

using namespace std;

PrescriptionMedicine::PrescriptionMedicine(string_view n, string_view m, string_view s,
                                   string_view exp, int p, string_view cat, double temp,
                                   string_view prescNum, bool strict)
    : Medicine(n, m, s, exp, p, cat, temp), 
      prescriptionNumber(prescNum), isStrictReporting(strict) {}

void PrescriptionMedicine::setPrescriptionNumber(string_view num) { prescriptionNumber = num; }
void PrescriptionMedicine::setStrictReporting(bool strict) { isStrictReporting = strict; }

void PrescriptionMedicine::printInfo() const {
    Medicine::printInfo(); 
    cout << "  [PRESCRIPTION] Number: " << prescriptionNumber 
         << ", Strict: " << (isStrictReporting ? "Yes" : "No") << "\n";
}