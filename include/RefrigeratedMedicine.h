#pragma once
#include "Medicine.h"

struct RefrigeratedInfo {
    std::string_view name, manuf, serie, exp, cat;
    int packs, shelfLife;
    double temp;
};

class RefrigeratedMedicine : public Medicine {
private:
    int shelfLifeAfterOpening;

public:
    explicit RefrigeratedMedicine(const RefrigeratedInfo& info);
    void setShelfLifeAfterOpening(int days);
    void printInfo() const override;
};