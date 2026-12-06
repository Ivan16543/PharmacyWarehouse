#include "../include/PharmacyWarehouse.h"
#include <iostream>
#include <string>

using namespace std;

PharmacyWarehouse::PharmacyWarehouse(string_view name) : warehouseName(name) {}
string PharmacyWarehouse::getName() const { return warehouseName; }
int PharmacyWarehouse::getCount() const { return (int)medicines.size(); }

void PharmacyWarehouse::addMedicine(shared_ptr<Medicine> m) {
    if ((int)medicines.size() >= MAX_CAPACITY) {
        throw OverflowError("Warehouse is full!");
    }
    medicines.push_back(m);
}

shared_ptr<Medicine> PharmacyWarehouse::findByName(string_view n) {
    for (const auto& m : medicines) {
        if (m->getName() == n) return m;
    }
    throw NotFoundError("Medicine not found: " + string(n));
}

bool PharmacyWarehouse::issueMedicine(string_view n, int count) {
    auto m = findByName(n);
    return m->issue(count);
}

void PharmacyWarehouse::receiveMedicine(string_view n, int count) {
    auto m = findByName(n);
    m->receive(count);
}

int PharmacyWarehouse::removeExpired() {
    int removed = 0;
    vector<shared_ptr<Medicine>> valid;
    for (const auto& m : medicines) {
        if (m->isExpired()) { ++removed; }
        else { valid.push_back(m); }
    }
    medicines = valid;
    return removed;
}

void PharmacyWarehouse::printStockReport() const {
    cout << "\n  WAREHOUSE: " << warehouseName << " (Total: " << medicines.size() << "/" << MAX_CAPACITY << ")\n\n";
    if (medicines.empty()) { cout << "  Warehouse is empty.\n"; return; }
    for (const auto& m : medicines) {
        m->printInfo();
        cout << "\n";
    }
}