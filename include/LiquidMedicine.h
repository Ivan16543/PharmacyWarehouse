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
    bool needsEquipment;
};

class LiquidMedicine : public Medicine {
private:
    bool needsEquipment; // Нужно ли спец. оборудование (шприц/капельница)

public:
    explicit LiquidMedicine(const LiquidInfo& info);
    void setNeedsEquipment(bool needs);
    
    // Уникальный метод
    std::string getUsageType() const;
    
    void printInfo() const override;
};