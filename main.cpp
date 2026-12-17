#include <fstream> 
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
#include "include/FileManager.h"
#include "exceptions/PharmacyException.h"
#include "include/STLProcessor.h"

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

void addRefrigeratedMedicine(PharmacyWarehouse& warehouse) {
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
    } 
    catch (const InvalidDataError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
    catch (const OverflowError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
}

void addOintmentMedicine(PharmacyWarehouse& warehouse) {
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
    } 
    catch (const InvalidDataError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
    catch (const OverflowError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
}

void addLiquidMedicine(PharmacyWarehouse& warehouse) {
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
    cout << "  1. Injection\n";
    cout << "  2. IV Drip\n";
    cout << "  3. Spray\n";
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
    } 
    catch (const InvalidDataError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
    catch (const OverflowError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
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
        case 1: addRefrigeratedMedicine(warehouse); break;
        case 2: addOintmentMedicine(warehouse); break;
        case 3: addLiquidMedicine(warehouse); break;
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void demonstratePolymorphism(const PharmacyWarehouse& warehouse) {
    cout << "\n--- Polymorphism Demonstration (Lab 4) ---\n";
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

void demonstrateExceptions(PharmacyWarehouse& warehouse) {
    int choice = -1;
    do {
        cout << "\n--- Exception Handling Demonstration ---\n";
        cout << "Choose an error to test:\n";
        cout << "  1. InvalidDataError (Negative packs)\n";
        cout << "  2. ExpiredError (Expired medicine)\n";
        cout << "  3. NotFoundError (Non-existent)\n";
        cout << "  4. IndexError (Wrong index)\n";
        cout << "  5. EmptyCollectionError (Empty coll)\n";
        cout << "  6. OverflowError (Full warehouse)\n";
        cout << "  0. Back\n";
        
        choice = readInt("Your choice: ");

        switch (choice) {
        case 1: {
            string name = readLine("Name: ");
            int packs = readInt("Number of packs (try -5): ");
            try {
                RefrigeratedInfo info{name, "Test", "T-01", "01.01.2030", "Rx", packs, 20.0, "No", 30};
                auto m = make_shared<RefrigeratedMedicine>(info);
                cout << "  [OK] Created.\n";
            } catch (const InvalidDataError& e) {
                cout << "  [CAUGHT InvalidDataError] " << e.what() << "\n";
            }
            break;
        }
        case 2: {
            try {
                RefrigeratedInfo info{"OldVaccine", "Test", "S-OLD", "01.01.2020", "Rx", 10, 20.0, "No", 30};
                auto oldMed = make_shared<RefrigeratedMedicine>(info);
                oldMed->issue(1);
                cout << "  [OK] Issued.\n";
            } catch (const ExpiredError& e) {
                cout << "  [CAUGHT ExpiredError] " << e.what() << "\n";
            }
            break;
        }
        case 3: {
            string name = readLine("Enter name to find: ");
            try {
                auto m = warehouse.findByName(name);
                cout << "  Found: " << m->getName() << "\n";
            } catch (const NotFoundError& e) {
                cout << "  [CAUGHT NotFoundError] " << e.what() << "\n";
            }
            break;
        }
        case 4: {
            Collection<int> coll;
            coll.add(10);
            int index = readInt("Enter index (try 5): ");
            try {
                cout << "  Element: " << coll.get(index) << "\n";
            } catch (const IndexError& e) {
                cout << "  [CAUGHT IndexError] " << e.what() << "\n";
            }
            break;
        }
        case 5: {
            Collection<int> emptyColl;
            try {
                cout << "  First element: " << emptyColl.first() << "\n";
            } catch (const EmptyCollectionError& e) {
                cout << "  [CAUGHT EmptyCollectionError] " << e.what() << "\n";
            }
            break;
        }
        case 6: {
            PharmacyWarehouse fullWh("Overflow Test");
            try {
                for (int i = 0; i < 101; ++i) { 
                    RefrigeratedInfo info{"Med", "P", "S", "01.01.2030", "Rx", 1, 20.0, "No", 30};
                    fullWh.addMedicine(make_shared<RefrigeratedMedicine>(info));
                }
                cout << "  [OK] Filled.\n";
            } catch (const OverflowError& e) {
                cout << "  [CAUGHT OverflowError] " << e.what() << "\n";
            }
            break;
        }
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void printWarehouseMenu() {
    cout << "\nMENU: WAREHOUSE\n";
    cout << "  1. Show all medicines\n";
    cout << "  2. Find medicine by name\n";
    cout << "  3. Issue medicine\n";
    cout << "  4. Dispose expired medicines\n";
    cout << "  5. Demonstrate Polymorphism\n";
    cout << "  6. Demonstrate Exception Handling\n";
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
            try {
                auto m = warehouse.findByName(name);
                m->printInfo();
            } catch (const NotFoundError& e) {
                cout << "  [CAUGHT NotFoundError] " << e.what() << "\n";
            }
            break;
        }
        case 3: {
            string name = readLine("Name: ");
            int cnt = readInt("Count: ");
            try {
                warehouse.issueMedicine(name, cnt);
                cout << "  [OK] Issued.\n";
            } 
            catch (const ExpiredError& e) {
                cout << "  [CAUGHT ExpiredError] " << e.what() << "\n";
            }
            catch (const NotFoundError& e) {
                cout << "  [CAUGHT NotFoundError] " << e.what() << "\n";
            }
            catch (const InvalidDataError& e) {
                cout << "  [CAUGHT InvalidDataError] " << e.what() << "\n";
            }
            break;
        }
        case 4: {
            int removed = warehouse.removeExpired();
            cout << "  Items disposed: " << removed << "\n";
            break;
        }
        case 5: demonstratePolymorphism(warehouse); break; 
        case 6: demonstrateExceptions(warehouse); break;
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void demonstrateTemplates(const PharmacyWarehouse& warehouse) {
    cout << "\n--- Template Demonstration (Lab 5) ---\n";

    Collection<int> intColl;
    intColl.add(10);
    intColl.add(20);
    intColl.add(30);
    intColl.add(40);

    cout << "\n--- Original Collection ---\n";
    intColl.print();

    cout << "\n--- get(2) (element at index 2) ---\n";
    try {
        cout << "  Element: " << intColl.get(2) << "\n";
    } catch (const IndexError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }

    cout << "\n--- removeAt(1) (removing 20) ---\n";
    try {
        intColl.removeAt(1);
    } catch (const IndexError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }
    intColl.print();

    cout << "\n--- find(x > 25) ---\n";
    try {
        const int* found = intColl.find([](int x) { return x > 25; });
        cout << "  Found: " << *found << "\n";
    } catch (const NotFoundError& e) {
        cout << "  [CAUGHT] " << e.what() << "\n";
    }

    cout << "\n--- Collection of STRINGs ---\n";
    Collection<string> strColl;
    strColl.add("Aspirin");
    strColl.add("Paracetamol");
    strColl.print();

    cout << "\n--- Collection of MEDICINE (Custom Type) ---\n";
    
    const auto& medColl = warehouse.getMedicines();
    
    if (medColl.size() == 0) {
        cout << "  (Warehouse is empty, no medicines to show)\n";
    } else {
        for (size_t i = 0; i < medColl.size(); ++i) {
            cout << "  [" << i << "] " << medColl.get(i)->getName() << "\n";
        }
    }
}

void printFileMenu() {
    cout << "\n!FILE OPERATIONS!\n";
    cout << "1. Save current state to file (save.txt)\n";
    cout << "2. Load state from file (save.txt)\n";
    cout << "3. Generate text report (report.txt)\n";
    cout << "4. View log file (log.txt)\n";
    cout << "0. Back\n";
}

void fileSubMenu(PharmacyWarehouse& warehouse) {
    int choice = -1;
    do {
        printFileMenu();
        choice = readInt("Choice: ");
        switch (choice) {
        case 1:
            try {
                FileManager::saveToFile(warehouse, "save.txt");
                cout << "  Data saved successfully.\n";
            } catch (const PharmacyException& e) {   // <-- конкретное
                cout << "  [ERROR] " << e.what() << "\n";
            }
            break;
        case 2:
            try {
                FileManager::loadFromFile(warehouse, "save.txt");
                cout << "  Data loaded successfully.\n";
            } catch (const PharmacyException& e) {   // <-- конкретное
                cout << "  [ERROR] " << e.what() << "\n";
            }
            break;
        case 3:
            try {
                FileManager::generateReport(warehouse, "report.txt");
                cout << "  Report generated successfully.\n";
            } catch (const PharmacyException& e) {   // <-- конкретное
                cout << "  [ERROR] " << e.what() << "\n";
            }
            break;
        case 4: {
            ifstream log("log.txt");
            cout << "\n--- LOG ---\n";
            string line;
            while (getline(log, line)) cout << line << "\n";
            break;
        }
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

// ==========================================
// МЕНЮ 5: STL (ЛАБА 8)
// ==========================================
void printSTLMenu() {
    cout << "\n!STL OPERATIONS (Lab 8)!\n";
    cout << "1. Group medicines by category (map)\n";
    cout << "2. Unique manufacturers (set)\n";
    cout << "3. Sort medicines by packs (vector + sort)\n";
    cout << "4. Find medicines with packs >= min (find_if)\n";
    cout << "5. Count medicines by category (count_if)\n";
    cout << "6. Min and Max packs (minmax_element)\n";
    cout << "7. Average packs\n";
    cout << "8. Expired medicines list (list + copy_if)\n";
    cout << "0. Back\n";
}

void stlSubMenu(const PharmacyWarehouse& warehouse) {
    int choice = -1;
    do {
        printSTLMenu();
        choice = readInt("Choice: ");

        switch (choice) {
        case 1: {
            auto groups = STLProcessor::groupByCategory(warehouse);
            cout << "\n--- Grouped by Category (map) ---\n";
            if (groups.empty()) {
                cout << "  Warehouse is empty.\n";
                break;
            }
            for (const auto& [cat, vec] : groups) {
                cout << "Category: " << cat << " (" << vec.size() << " items)\n";
                for (const auto& m : vec) {
                    cout << "  - " << m->getName()
                         << " | series: " << m->getSeries()
                         << " | packs: " << m->getPacks() << "\n";
                }
            }
            break;
        }
        case 2: {
            auto manufacturers = STLProcessor::getUniqueManufacturers(warehouse);
            cout << "\n--- Unique Manufacturers (set) ---\n";
            if (manufacturers.empty()) {
                cout << "  None.\n";
                break;
            }
            for (const auto& manuf : manufacturers) {
                cout << "  - " << manuf << "\n";
            }
            break;
        }
        case 3: {
            cout << "\nSort order: 1 - ascending, 2 - descending: ";
            int order = readInt("");
            auto sorted = STLProcessor::sortByPacks(warehouse, order == 1);
            cout << "\n--- Sorted by Packs (vector + sort) ---\n";
            if (sorted.empty()) {
                cout << "  Warehouse is empty.\n";
                break;
            }
            for (const auto& m : sorted) {
                cout << "  " << m->getName() << ": " << m->getPacks() << " packs\n";
            }
            break;
        }
        case 4: {
            int minPacks = readInt("Enter min packs: ");
            auto found = STLProcessor::findByMinPacks(warehouse, minPacks);
            cout << "\n--- Found " << found.size() << " items (find_if) ---\n";
            for (const auto& m : found) {
                cout << "  - " << m->getName() << " (" << m->getPacks() << " packs)\n";
            }
            break;
        }
        case 5: {
            string cat = readLine("Enter category: ");
            int count = STLProcessor::countByCategory(warehouse, cat);
            cout << "Count for category '" << cat << "': " << count << " (count_if)\n";
            break;
        }
        case 6: {
            auto [minP, maxP] = STLProcessor::getMinMaxPacks(warehouse);
            cout << "Min packs: " << minP << ", Max packs: " << maxP << " (minmax_element)\n";
            break;
        }
        case 7: {
            cout << "Average packs: " << STLProcessor::getAveragePacks(warehouse) << "\n";
            break;
        }
        case 8: {
            auto expired = STLProcessor::getExpiredList(warehouse);
            cout << "\n--- Expired Medicines (list + copy_if) ---\n";
            if (expired.empty()) {
                cout << "  No expired medicines.\n";
                break;
            }
            for (const auto& m : expired) {
                cout << "  - " << m->getName()
                     << " (exp: " << m->getExpiryDate() << ")\n";
            }
            break;
        }
        case 0: break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);
}

void printMainMenu() {
    cout << "\nMAIN MENU\n";
    cout << "  1. Add Medicine to Warehouse\n";
    cout << "  2. Warehouse Management (Lab 4 & 6)\n";
    cout << "  3. Template Demonstration (Lab 5)\n";
    cout << "  4. File Operations (Lab 7)\n";
    cout << "  5. STL Operations (Lab 8)\n";   // <-- НОВЫЙ ПУНКТ
    cout << "  0. Exit\n";
}

int main() {
    FileManager::logAction("Program started");

    PharmacyWarehouse warehouse("Main Pharmacy Warehouse N1");
    int choice = -1;
    do {
        printMainMenu();
        choice = readInt("Your choice: ");

        switch (choice) {
        case 1: medicineSubMenu(warehouse);     break;
        case 2: warehouseSubMenu(warehouse);    break;
        case 3: demonstrateTemplates(warehouse);break;
        case 4: fileSubMenu(warehouse);         break;
        case 5: stlSubMenu(warehouse);          break;   // <-- ВЫЗОВ ЛАБЫ 8
        case 0: cout << "\nExit. Goodbye!\n";   break;
        default: cout << "  [!] Invalid choice.\n"; break;
        }
    } while (choice != 0);

    FileManager::logAction("Program finished");
    return 0;
}