#include "../include/OverTheCounterMedicine.h"
#include <iostream>

using namespace std;

OverTheCounterMedicine::OverTheCounterMedicine(const OTCInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      instruction(info.instr) {}

void OverTheCounterMedicine::setInstruction(string_view instr) { instruction = instr; }

void OverTheCounterMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [OTC] Instruction: " << instruction << "\n";
}