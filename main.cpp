#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
#include <memory> 

#include "include/Medicine.h"
#include "include/PrescriptionMedicine.h"
#include "include/OverTheCounterMedicine.h"
#include "include/RefrigeratedMedicine.h"
#include "include/PharmacyWarehouse.h"

using namespace std;

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) { clearInput(); return value; }
        cout << "  [!] Error: enter an integer number.\n";
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value) { clearInput(); return value; }
        cout << "  [!] Error: enter a number.\n";
        clearInput();
    }
}

string readLine(const string& prompt) {
    string value;
    cout << prompt;
    getline(cin, value);
    return value;
}

void printMedicineMenu() {
    cout << "\nMENU: BASIC MEDICINE\n";
    cout << "  1. Create new basic medicine\n";
    cout << "  2. Show current medicine\n";
    cout << "  3. Change name\n";
    cout << "  4. Change manufacturer\n";
    cout << "  5. Change series\n";
    cout << "  6. Change category\n";
    cout << "  7. Change number of packs\n";
    cout << "  8. Change storage temperature\n";
    cout << "  9. Change expiry date\n";
    cout << " 10. Check if expired\n";
    cout << " 11. Send medicine to warehouse\n";
    cout << "  0. Back\n";
}

void medicineSubMenu(PharmacyWarehouse& warehouse) {
    Medicine med;
    int choice = -1;
    do {
        printMedicineMenu();
        choice = readInt("Your choice: ");

        switch (choice) {
        case 1: {
            cout << "\n--- Create basic medicine ---\n";
            string name  = readLine("Name: ");
            string manuf = readLine("Manufacturer: ");
            string serie = readLine("Series: ");
            string exp   = readLine("Expiry date (DD.MM.YYYY): ");
            int    packs = readInt("Number of packs: ");
            string cat   = readLine("Category: ");
            double temp  = readDouble("Temperature (C): ");
            try {
                med = Medicine(name, manuf, serie, exp, packs, cat, temp);
                cout << "  [OK] Medicine created.\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 2: 
            cout << "\n--- Current medicine ---\n"; 
            med.printInfo(); 
            break;
        case 3: 
            med.setName(readLine("New name: "));    
            cout << "  [OK]\n"; 
            break;
        case 4: 
            med.setManufacturer(readLine("New manufacturer: ")); 
            cout << "  [OK]\n"; 
            break;
        case 5: 
            med.setSeries(readLine("New series: "));      
            cout << "  [OK]\n"; 
            break;
        case 6: 
            med.setCategory(readLine("New category: "));
            cout << "  [OK]\n"; 
            break;
        case 7: 
            try { med.setPacks(readInt("New number of packs: ")); cout << "  [OK]\n"; } 
            catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; } 
            break;
        case 8: 
            try { med.setTemperature(readDouble("New temperature: ")); cout << "  [OK]\n"; } 
            catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; } 
            break;
        case 9: 
            try { med.setExpiryDate(readLine("New expiry date: ")); cout << "  [OK]\n"; } 
            catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; } 
            break;
        case 10: 
            cout << "  Medicine is " << (med.isExpired() ? "EXPIRED" : "VALID") << "\n"; 
            break;
        case 11: {
            try {
                auto m = make_shared<Medicine>(med);
                warehouse.addMedicine(m);
                cout << "  Medicine sent to warehouse.\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 0: 
            cout << "  Returning to menu.\n"; 
            break;
        default: 
            cout << "  [!] Invalid choice.\n"; 
            break;
        }
    } while (choice != 0);
}

void printWarehouseMenu() {
    cout << "\nMENU: WAREHOUSE\n";
    cout << "  1. Show all medicines\n";
    cout << "  2. Find medicine by name\n";
    cout << "  3. Receive medicine\n";
    cout << "  4. Issue medicine\n";
    cout << "  5. Dispose expired medicines\n";
    cout << "  6. Show only expired\n";
    cout << "  7. Show only available for issue\n";
    cout << "  8. Operator demonstration (Lab 2)\n";
    cout << "  9. Add PRESCRIPTION medicine (Lab 3)\n";
    cout << " 10. Add OTC medicine (Lab 3)\n";
    cout << " 11. Add REFRIGERATED medicine (Lab 3)\n";
    cout << "  0. Back\n";
}

void addPrescriptionMedicine(PharmacyWarehouse& warehouse) {
    cout << "\n--- Add Prescription Medicine ---\n";
    PrescriptionInfo info;
    info.name  = readLine("Name: ");
    info.manuf = readLine("Manufacturer: ");
    info.serie = readLine("Series: ");
    info.exp   = readLine("Expiry date (DD.MM.YYYY): ");
    info.packs = readInt("Number of packs: ");
    info.cat   = readLine("Category: ");
    info.temp  = readDouble("Temperature (C): ");
    info.prescNum = readLine("Prescription Number: ");
    info.strict = (readInt("Strict reporting? (1 - Yes, 0 - No): ") == 1);

    try {
        auto p = make_shared<PrescriptionMedicine>(info);
        warehouse.addMedicine(p);
        cout << "  [OK] Prescription medicine added.\n";
    } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
}

void addOverTheCounterMedicine(PharmacyWarehouse& warehouse) {
    cout << "\n--- Add OTC Medicine ---\n";
    OTCInfo info;
    info.name  = readLine("Name: ");
    info.manuf = readLine("Manufacturer: ");
    info.serie = readLine("Series: ");
    info.exp   = readLine("Expiry date (DD.MM.YYYY): ");
    info.packs = readInt("Number of packs: ");
    info.cat   = readLine("Category: ");
    info.temp  = readDouble("Temperature (C): ");
    info.instr = readLine("Instruction: ");

    try {
        auto p = make_shared<OverTheCounterMedicine>(info);
        warehouse.addMedicine(p);
        cout << "  [OK] OTC medicine added.\n";
    } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
}

void addRefrigeratedMedicine(PharmacyWarehouse& warehouse) {
    cout << "\n--- Add Refrigerated Medicine ---\n";
    RefrigeratedInfo info;
    info.name  = readLine("Name: ");
    info.manuf = readLine("Manufacturer: ");
    info.serie = readLine("Series: ");
    info.exp   = readLine("Expiry date (DD.MM.YYYY): ");
    info.packs = readInt("Number of packs: ");
    info.cat   = readLine("Category: ");
    info.temp  = readDouble("Temperature (C): ");
    info.shelfLife = readInt("Shelf life after opening (days): ");

    try {
        auto p = make_shared<RefrigeratedMedicine>(info);
        warehouse.addMedicine(p);
        cout << "  [OK] Refrigerated medicine added.\n";
    } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
}

void demonstrateOperators(PharmacyWarehouse& warehouse) {
    cout << "\n--- Operator Demonstration (Lab 2) ---\n";
    Medicine m1;
    Medicine m2;
    
    cout << "Enter first medicine:\n";
    cin >> m1; clearInput(); 
    cout << "\nEnter second medicine:\n";
    cin >> m2; clearInput();

    cout << "\nOutput via operator<< :\n";
    cout << m1 << "\n\n" << m2 << "\n\n";

    cout << "Comparison operator== (by series): ";
    if (m1 == m2) cout << "IDENTICAL.\n"; else cout << "DIFFERENT.\n";

    cout << "Comparison operator< (by expiry date): ";
    if (m1 < m2) cout << "First EXPIRES EARLIER.\n";
    else if (m1 > m2) cout << "First EXPIRES LATER.\n";
    else cout << "Same date.\n";

    cout << "Friend function hasSpecialStorage: ";
    if (hasSpecialStorage(m1)) cout << "First needs REFRIGERATION.\n";
    else cout << "First stored at ROOM TEMP.\n";

    cout << "\nAdding two via operator+= ...\n";
    auto p1 = make_shared<Medicine>(m1);
    auto p2 = make_shared<Medicine>(m2);
    warehouse += p1; 
    warehouse += p2;
    
    cout << "Removing one via operator-= ...\n";
    warehouse -= p1; 
}

void warehouseSubMenu(PharmacyWarehouse& warehouse) {
    int choice = -1;
    do {
        printWarehouseMenu();
        choice = readInt("Your choice: ");

        switch (choice) {
        case 1: warehouse.printStockReport(); break;
        case 2: {
            cout << "\n--- Search ---\n";
            string name = readLine("Name: ");
            if (auto m = warehouse.findByName(name)) { m->printInfo(); }
            else { cout << "  Not found.\n"; }
            break;
        }
        case 3: {
            cout << "\n--- Receive ---\n";
            string name = readLine("Name: ");
            int cnt = readInt("Count: ");
            try {
                warehouse.receiveMedicine(name, cnt);
                if (auto m = warehouse.findByName(name)) cout << "  [OK] Remaining: " << m->getPacks() << "\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 4: {
            cout << "\n--- Issue ---\n";
            string name = readLine("Name: ");
            int cnt = readInt("Count: ");
            try {
                warehouse.issueMedicine(name, cnt);
                if (auto m = warehouse.findByName(name)) cout << "  [OK] Remaining: " << m->getPacks() << "\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 5: {
            cout << "\n--- Dispose expired ---\n";
            int removed = warehouse.removeExpired();
            cout << "  Items disposed: " << removed << "\n";
            break;
        }
        case 6: warehouse.printExpired();   break;
        case 7: warehouse.printAvailable(); break;
        case 8: demonstrateOperators(warehouse); break;
        case 9:  addPrescriptionMedicine(warehouse); break;
        case 10: addOverTheCounterMedicine(warehouse); break;
        case 11: addRefrigeratedMedicine(warehouse); break;
        case 0: 
            cout << "  Returning to menu.\n"; 
            break;
        default: 
            cout << "  [!] Invalid choice.\n"; 
            break;
        }
    } while (choice != 0);
}

void printMainMenu() {
    cout << "\nMAIN MENU\n";
    cout << "  1. Basic Medicine\n";
    cout << "  2. Warehouse\n";
    cout << "  0. Exit\n";
}

int main() {
    PharmacyWarehouse warehouse("Main Pharmacy Warehouse N1");
    int choice = -1;
    do {
        printMainMenu();
        choice = readInt("Your choice: ");

        switch (choice) {
        case 1: medicineSubMenu(warehouse);   break;
        case 2: warehouseSubMenu(warehouse);  break;
        case 0: cout << "\nExit. Goodbye!\n"; break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);

    return 0;
}