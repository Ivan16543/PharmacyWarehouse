#pragma once
#include "Medicine.h"

struct PrescriptionInfo {
    std::string_view name;
    std::string_view manuf;
    std::string_view serie;
    std::string_view exp;
    std::string_view cat;
    std::string_view prescNum;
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