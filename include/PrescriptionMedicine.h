#pragma once
#include "Medicine.h"

// Sonar fix: используем структуру, чтобы не передавать 9 параметров
struct PrescriptionInfo {
    std::string_view name, manuf, serie, exp, cat, prescNum;
    int packs;
    double temp;
    bool strict;
};

class PrescriptionMedicine : public Medicine {
private:
    std::string prescriptionNumber;
    bool isStrictReporting;

public:
    explicit PrescriptionMedicine(const PrescriptionInfo& info);
    void setPrescriptionNumber(std::string_view num);
    void setStrictReporting(bool strict);
    void printInfo() const override; 
};