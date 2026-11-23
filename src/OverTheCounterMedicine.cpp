#include "../include/OverTheCounterMedicine.h"
#include <iostream>

using namespace std;

OverTheCounterMedicine::OverTheCounterMedicine(string_view n, string_view m, string_view s,
                                       string_view exp, int p, string_view cat, double temp,
                                       string_view instr)
    : Medicine(n, m, s, exp, p, cat, temp), instruction(instr) {}

void OverTheCounterMedicine::setInstruction(string_view instr) { instruction = instr; }

void OverTheCounterMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [OTC] Instruction: " << instruction << "\n";
}