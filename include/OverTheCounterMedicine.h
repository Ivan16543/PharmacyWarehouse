#pragma once
#include "Medicine.h"

struct OTCInfo {
    std::string_view name;
    std::string_view manuf;
    std::string_view serie;
    std::string_view exp;
    std::string_view cat;
    std::string_view instr;
    int packs;
    double temp;
};

class OverTheCounterMedicine : public Medicine {
private:
    std::string instruction;

public:
    explicit OverTheCounterMedicine(const OTCInfo& info);
    void setInstruction(std::string_view instr);
    void printInfo() const override;
};