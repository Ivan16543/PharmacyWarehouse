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
    std::string_view openingDate; 
    int shelfLifeDays;
};

class RefrigeratedMedicine : public Medicine {
private:
    std::string openingDate;
    int shelfLifeDays;

public:

std::string getOpeningDate() const { return openingDate; }
int getShelfLifeDays() const { return shelfLifeDays; }

    explicit RefrigeratedMedicine(const RefrigeratedInfo& info);
    std::string getType() const override;
    std::string getActionAdvice() const override;
    bool isUsableAfterOpening() const;
    void printInfo() const override;
};