#pragma once
#include "Medicine.h"

class OverTheCounterMedicine : public Medicine {
private:
    std::string instruction;

public:
    OverTheCounterMedicine(std::string_view n, std::string_view m, std::string_view s,
                       std::string_view exp, int p, std::string_view cat, double temp,
                       std::string_view instr);
                       
    void setInstruction(std::string_view instr);
    
    void printInfo() const override;
};