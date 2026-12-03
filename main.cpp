#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>
#include <memory> 
#include <vector>

#include "include/Medicine.h"
#include "include/RefrigeratedMedicine.h"
#include "include/OintmentMedicine.h"
#include "include/LiquidMedicine.h"
#include "include/PharmacyWarehouse.h"
#include "include/Collection.h"
#include "include/TemplateUtils.h"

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
    cout << "\nMENU: ADD MEDICINE\n";
    cout << "  1. Add Refrigerated Medicine\n";
    cout << "  2. Add Ointment Medicine\n";
    cout << "  3. Add Liquid Medicine\n";
    cout << "  0. Back\n";
}

void medicineSubMenu(PharmacyWarehouse& warehouse) {
    int choice = -1;
    do {
        printMedicineMenu();
        choice = readInt("Your choice: ");
        switch (choice) {
        case 1: {
            cout << "\n--- Create Refrigerated Medicine ---\n";
            RefrigeratedInfo info;
            info.name  = readLine("Name: ");
            info.manuf = readLine("Manufacturer: ");
            info.serie = readLine("Series: ");
            info.exp   = readLine("Expiry date (DD.MM.YYYY): ");
            info.cat   = readLine("Category: ");
            info.packs = readInt("Number of packs: ");
            info.temp  = readDouble("Temperature (C): ");
            info.openingDate = readLine("Opening date (DD.MM.YYYY) or 'No': ");
            info.shelfLifeDays = readInt("Shelf life after opening (days): ");
            try {
                auto p = make_shared<RefrigeratedMedicine>(info);
                warehouse.addMedicine(p);
                cout << "  [OK] Added to warehouse.\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 2: {
            cout << "\n--- Create Ointment Medicine ---\n";
            OintmentInfo info;
            info.name  = readLine("Name: ");
            info.manuf = readLine("Manufacturer: ");
            info.serie = readLine("Series: ");
            info.exp   = readLine("Expiry date (DD.MM.YYYY): ");
            info.cat   = readLine("Category: ");
            info.packs = readInt("Number of packs: ");
            info.temp  = readDouble("Temperature (C): ");
            info.viscosity = readDouble("Viscosity (%): ");
            try {
                auto p = make_shared<OintmentMedicine>(info);
                warehouse.addMedicine(p);
                cout << "  [OK] Added to warehouse.\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 3: {
            cout << "\n--- Create Liquid Medicine ---\n";
            LiquidInfo info;
            info.name  = readLine("Name: ");
            info.manuf = readLine("Manufacturer: ");
            info.serie = readLine("Series: ");
            info.exp   = readLine("Expiry date (DD.MM.YYYY): ");
            info.cat   = readLine("Category: ");
            info.packs = readInt("Number of packs: ");
            info.temp  = readDouble("Temperature (C): ");
            
            cout << "Select usage type:\n";
            cout << "  1. Injection (needs syringe)\n";
            cout << "  2. IV Drip (needs IV bag)\n";
            cout << "  3. Spray / Drops (no equipment)\n";
            
            if (int uChoice = readInt("Your choice (1-3): "); uChoice == 1) {
                info.usageType = "Injection";
            } else if (uChoice == 2) {
                info.usageType = "IV Drip";
            } else {
                info.usageType = "Spray";
            }

            try {
                auto p = make_shared<LiquidMedicine>(info);
                warehouse.addMedicine(p);
                cout << "  [OK] Added to warehouse.\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void demonstratePolymorphism(const PharmacyWarehouse& warehouse) {
    cout << "\n--- Polymorphism Demonstration (Lab 4) ---\n";
    cout << "Iterating through warehouse collection:\n";
    warehouse.printStockReport(); 
    
    cout << "\n--- Specific polymorphic actions (Demo) ---\n";
    vector<shared_ptr<Medicine>> demoCollection;
    
    demoCollection.push_back(make_shared<RefrigeratedMedicine>(RefrigeratedInfo{"Vaccine", "Pfizer", "VF-01", "01.01.2027", "Rx", 10, 5.0, "No", 30}));
    demoCollection.push_back(make_shared<OintmentMedicine>(OintmentInfo{"Zinc Ointment", "Pharm", "ZO-02", "01.01.2028", "OTC", 20, 20.0, 65.0}));
    demoCollection.push_back(make_shared<LiquidMedicine>(LiquidInfo{"Insulin", "Novo", "IN-03", "01.05.2026", "Rx", 15, 5.0, "Injection"}));

    for (const auto& med : demoCollection) {
        cout << "----------------------------------------\n";
        cout << "Type: " << med->getType() << "\n";
        cout << "Action: " << med->getActionAdvice() << "\n";
    }
    cout << "----------------------------------------\n";
}

void printWarehouseMenu() {
    cout << "\nMENU: WAREHOUSE\n";
    cout << "  1. Show all medicines\n";
    cout << "  2. Find medicine by name\n";
    cout << "  3. Issue medicine\n";
    cout << "  4. Dispose expired medicines\n";
    cout << "  5. Demonstrate Polymorphism\n";
    cout << "  0. Back\n";
}

void warehouseSubMenu(PharmacyWarehouse& warehouse) {
    int choice = -1;
    do {
        printWarehouseMenu();
        choice = readInt("Your choice: ");

        switch (choice) {
        case 1: warehouse.printStockReport(); break;
        case 2: {
            string name = readLine("Name: ");
            if (auto m = warehouse.findByName(name)) { m->printInfo(); }
            else { cout << "  Not found.\n"; }
            break;
        }
        case 3: {
            string name = readLine("Name: ");
            int cnt = readInt("Count: ");
            try {
                warehouse.issueMedicine(name, cnt);
                cout << "  [OK] Issued.\n";
            } catch (const MedicineError& e) { cout << "  ERROR: " << e.what() << "\n"; }
            break;
        }
        case 4: {
            int removed = warehouse.removeExpired();
            cout << "  Items disposed: " << removed << "\n";
            break;
        }
        case 5: demonstratePolymorphism(warehouse); break; 
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void demonstrateTemplates(const PharmacyWarehouse& warehouse) {
    cout << "\n--- Template Demonstration ---\n";

    cout << "\n--- Collection of int ---\n";
    Collection<int> intColl;
    intColl.add(10);
    intColl.add(20);
    intColl.add(30);
    intColl.print();
    cout << "  Index of 20: " << intColl.find(20) << "\n";

    cout << "\n--- Collection of string ---\n";
    Collection<string> strColl;
    strColl.add("Aspirin");
    strColl.add("Paracetamol");
    strColl.add("Ibuprofen");
    strColl.print();
    cout << "  Index of 'Paracetamol': " << strColl.find("Paracetamol") << "\n";

    cout << "\n--- Collection of medicine (Custom Type) ---\n";
    Collection<shared_ptr<Medicine>> medColl;
    
    const auto& stock = warehouse.getMedicines();
    
    if (stock.empty()) {
        cout << "  (Warehouse is empty, adding a dummy to demo)\n";
        medColl.add(make_shared<RefrigeratedMedicine>(RefrigeratedInfo{"Vaccine", "Pfizer", "VF-01", "01.01.2027", "Rx", 10, 5.0, "No", 30}));
    } else {
        for (const auto& m : stock) {
            medColl.add(m);
        }
    }

    for (size_t i = 0; i < medColl.size(); ++i) {
        cout << "  [" << i << "] " << medColl.get(i)->getName() << "\n";
    }

    cout << "\n--- Template Function: Find First by Criteria (int) ---\n";
    try {
        auto criteria = [](int x) { return x > 15; };
        int found = findFirstByCriteria(intColl, criteria);
        cout << "  First int > 15: " << found << "\n";
    } catch (const CollectionError& e) { 
        cout << "  Error: " << e.what() << "\n";
    }
}

void printMainMenu() {
    cout << "\nMAIN MENU\n";
    cout << "  1. Add Medicine to Warehouse\n";
    cout << "  2. Warehouse Management\n";
    cout << "  3. Template Demonstration\n";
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
        case 3: demonstrateTemplates(warehouse); break; 
        case 0: cout << "\nExit. Goodbye!\n"; break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);

    return 0;
}