#pragma once
#include "Medicine.h"

struct LiquidInfo {
    std::string_view name;
    std::string_view manuf;
    std::string_view serie;
    std::string_view exp;
    std::string_view cat;
    int packs;
    double temp;
    std::string usageType;
};

class LiquidMedicine : public Medicine {
private:
    std::string usageType;

public:
    std::string getUsageType() const { return usageType; }
    explicit LiquidMedicine(const LiquidInfo& info);
    std::string getType() const override;
    std::string getActionAdvice() const override;
    std::string calculateRequiredEquipment() const;
    void printInfo() const override;
};