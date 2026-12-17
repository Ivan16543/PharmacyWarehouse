#pragma once
#include "Medicine.h"

struct OintmentInfo {
    std::string_view name;
    std::string_view manuf;
    std::string_view serie;
    std::string_view exp;
    std::string_view cat;
    int packs;
    double temp;
    double viscosity;
};

class OintmentMedicine : public Medicine {
private:
    double viscosity;

public:
    double getViscosity() const { return viscosity; }
    explicit OintmentMedicine(const OintmentInfo& info);
    std::string getType() const override;
    std::string getActionAdvice() const override;
    bool needsHeating() const;
    void printInfo() const override;
};