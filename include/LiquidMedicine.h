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
    explicit LiquidMedicine(const LiquidInfo& info);
    void setUsageType(std::string_view type);
    
    std::string getEquipment() const;   
    std::string getUsageTypeName() const; 
    
    void printInfo() const override;
};