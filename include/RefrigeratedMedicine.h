#pragma once
#include "Medicine.h"

struct RefrigeratedInfo {
    std::string_view name;
    std::string_view manuf;
    std::string_view serie;
    std::string_view exp;
    std::string_view cat;
    int packs;
    double temp;
    int shelfLife;
};

class RefrigeratedMedicine : public Medicine {
private:
    int shelfLifeAfterOpening;

public:
    explicit RefrigeratedMedicine(const RefrigeratedInfo& info);
    void setShelfLifeAfterOpening(int days);
    void printInfo() const override;
};