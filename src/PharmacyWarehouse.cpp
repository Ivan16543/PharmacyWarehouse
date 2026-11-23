#include "../include/PharmacyWarehouse.h"
#include <iostream>
#include <string>

using namespace std;

PharmacyWarehouse::PharmacyWarehouse(string_view name)
    : warehouseName(name) {}

string PharmacyWarehouse::getName() const { return warehouseName; }
int PharmacyWarehouse::getCount() const { return (int)medicines.size(); }

void PharmacyWarehouse::addMedicine(shared_ptr<Medicine> m) {
    if ((int)medicines.size() >= MAX_CAPACITY) {
        throw MedicineError("Warehouse is full!");
    }
    medicines.push_back(m);
}

shared_ptr<Medicine> PharmacyWarehouse::findByName(string_view n) {
    for (auto& m : medicines) {
        if (m->getName() == n) return m; // Используем -> вместо .
    }
    return nullptr;
}

bool PharmacyWarehouse::issueMedicine(string_view n, int count) {
    auto m = findByName(n);
    if (!m) throw MedicineError("Medicine not found: " + string(n));
    return m->issue(count);
}

void PharmacyWarehouse::receiveMedicine(string_view n, int count) {
    auto m = findByName(n);
    if (!m) throw MedicineError("Medicine not found: " + string(n));
    m->receive(count);
}

int PharmacyWarehouse::removeExpired() {
    int removed = 0;
    vector<shared_ptr<Medicine>> validMedicines; 

    for (const auto& med : medicines) {
        if (med->isExpired()) {
            cout << "  [DISPOSAL] " << med->getName() << "\n";
            ++removed;
        } else {
            validMedicines.push_back(med); 
        }
    }
    medicines = validMedicines; 
    return removed;
}

void PharmacyWarehouse::printStockReport() const {
    cout << "\n  WAREHOUSE: " << warehouseName << "\n";
    cout << "  Total items: " << medicines.size() << " / " << MAX_CAPACITY << "\n\n";
    if (medicines.empty()) { cout << "  Warehouse is empty.\n"; return; }
    
    for (const auto& m : medicines) {
        m->printInfo(); // Вызовется виртуальный метод конкретного класса!
        cout << "\n";
    }
}

void PharmacyWarehouse::printExpired() const {
    bool found = false;
    for (const auto& m : medicines) {
        if (m->isExpired()) { m->printInfo(); cout << "\n"; found = true; }
    }
    if (!found) cout << "  No expired medicines.\n";
}

void PharmacyWarehouse::printAvailable() const {
    bool found = false;
    for (const auto& m : medicines) {
        if (!m->isExpired()) { m->printInfo(); cout << "\n"; found = true; }
    }
    if (!found) cout << "  No available medicines.\n";
}

PharmacyWarehouse& PharmacyWarehouse::operator+=(shared_ptr<Medicine> med) {
    addMedicine(med);
    return *this;
}

PharmacyWarehouse& PharmacyWarehouse::operator-=(shared_ptr<Medicine> med) {
    for (auto it = medicines.begin(); it != medicines.end(); ++it) {
        if (*(*it) == *med) { // Сравниваем сами объекты (разыменовываем указатели)
            medicines.erase(it);
            cout << "  [OK] Medicine removed.\n";
            return *this;
        }
    }
    cout << "  ERROR: Medicine not found.\n";
    return *this;
}