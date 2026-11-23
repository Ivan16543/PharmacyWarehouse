#pragma once
#include "Medicine.h"

class PrescriptionMedicine : public Medicine {
private:
    std::string prescriptionNumber;
    bool isStrictReporting;

public:
    PrescriptionMedicine(std::string_view n, std::string_view m, std::string_view s,
                     std::string_view exp, int p, std::string_view cat, double temp,
                     std::string_view prescNum, bool strict);
                     
    void setPrescriptionNumber(std::string_view num);
    void setStrictReporting(bool strict);
    
    void printInfo() const override; 
};