#pragma once
#include "Medicine.h"

class RefrigeratedMedicine : public Medicine {
private:
    int shelfLifeAfterOpening;

public:
    RefrigeratedMedicine(std::string_view n, std::string_view m, std::string_view s,
                     std::string_view exp, int p, std::string_view cat, double temp,
                     int shelfLife);
                     
    void setShelfLifeAfterOpening(int days);
    
    void printInfo() const override;
};