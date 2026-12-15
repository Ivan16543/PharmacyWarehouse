#include "../include/PharmacyWarehouse.h"
#include <iostream>
#include <string>

#include "../exceptions/OverflowError.h"
#include "../exceptions/NotFoundError.h"

using namespace std;

PharmacyWarehouse::PharmacyWarehouse(string_view name) : warehouseName(name) {}

string PharmacyWarehouse::getName() const { return warehouseName; }

int PharmacyWarehouse::getCount() const { 
    return (int)medicines.size(); 
}

void PharmacyWarehouse::addMedicine(shared_ptr<Medicine> m) {
    if ((int)medicines.size() >= MAX_CAPACITY) {
        throw OverflowError("Warehouse is full! Max capacity reached.");
    }
    medicines.add(m); 
}

shared_ptr<Medicine> PharmacyWarehouse::findByName(string_view n) {
    try {
        const auto* found = medicines.find([&n](const shared_ptr<Medicine>& m) {
            return m->getName() == n;
        });
        return *found;
    } catch (const NotFoundError&) {
        throw NotFoundError("Medicine not found: " + string(n));
    }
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
    
    for (int i = (int)medicines.size() - 1; i >= 0; --i) {
        if (medicines.get(i)->isExpired()) {
            medicines.removeAt(i); 
            ++removed;
        }
    }
    return removed;
}

void PharmacyWarehouse::printStockReport() const {
    cout << "\n  WAREHOUSE: " << warehouseName << " (Total: " << medicines.size() << "/" << MAX_CAPACITY << ")\n\n";
    if (medicines.size() == 0) { 
        cout << "  Warehouse is empty.\n"; 
        return; 
    }
    
    for (size_t i = 0; i < medicines.size(); ++i) {
        medicines.get(i)->printInfo(); 
        cout << "\n";
    }
}

void PharmacyWarehouse::printExpired() const {
    bool found = false;
    for (size_t i = 0; i < medicines.size(); ++i) {
        if (medicines.get(i)->isExpired()) { 
            medicines.get(i)->printInfo(); 
            cout << "\n"; 
            found = true; 
        }
    }
    if (!found) cout << "  No expired medicines.\n";
}

void PharmacyWarehouse::printAvailable() const {
    bool found = false;
    for (size_t i = 0; i < medicines.size(); ++i) {
        if (!medicines.get(i)->isExpired()) { 
            medicines.get(i)->printInfo(); 
            cout << "\n"; 
            found = true; 
        }
    }
    if (!found) cout << "  No available medicines.\n";
}

PharmacyWarehouse& PharmacyWarehouse::operator+=(shared_ptr<Medicine> med) {
    addMedicine(med);
    return *this;
}

PharmacyWarehouse& PharmacyWarehouse::operator-=(shared_ptr<Medicine> med) {
    for (int i = 0; i < (int)medicines.size(); ++i) {
        if (*(medicines.get(i)) == *med) { 
            medicines.removeAt(i); 
            return *this;
        }
    }
    throw NotFoundError("Cannot remove: medicine not found");
}