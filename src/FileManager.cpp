#include "../include/FileManager.h"
#include "../include/RefrigeratedMedicine.h"
#include "../include/OintmentMedicine.h"
#include "../include/LiquidMedicine.h"
#include "../exceptions/InvalidDataError.h"
#include "../exceptions/NotFoundError.h"
#include "../exceptions/OverflowError.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <ctime>
#include <map>

using namespace std;

// ==========================================
// ЛОГИРОВАНИЕ
// ==========================================
static string getCurrentTime() {
    time_t now = time(nullptr);
    string t = ctime(&now);
    if (!t.empty() && t.back() == '\n') t.pop_back();
    return t;
}

void FileManager::logAction(const string& action, const string& filename) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << "[" << getCurrentTime() << "] " << action << "\n";
        file.close();
    }
}

void FileManager::logError(const string& error, const string& filename) {
    ofstream file(filename, ios::app);
    if (file.is_open()) {
        file << "[" << getCurrentTime() << "] [ERROR] " << error << "\n";
        file.close();
    }
}

// ==========================================
// НИЗКОУРОВНЕВОЕ СОХРАНЕНИЕ ПО ТИПАМ
// ==========================================
void FileManager::saveRefrigerated(ofstream& out, const shared_ptr<Medicine>& med) {
    auto r = dynamic_pointer_cast<RefrigeratedMedicine>(med);
    if (!r) return;
    out << "OPEN_DATE:" << r->getOpeningDate() << "\n";
    out << "SHELF_LIFE:" << r->getShelfLifeDays() << "\n";
}

void FileManager::saveOintment(ofstream& out, const shared_ptr<Medicine>& med) {
    auto o = dynamic_pointer_cast<OintmentMedicine>(med);
    if (!o) return;
    out << "VISCOSITY:" << o->getViscosity() << "\n";
}

void FileManager::saveLiquid(ofstream& out, const shared_ptr<Medicine>& med) {
    auto l = dynamic_pointer_cast<LiquidMedicine>(med);
    if (!l) return;
    out << "USAGE_TYPE:" << l->getUsageType() << "\n";
}

// ==========================================
// ВЫСОКОУРОВНЕВОЕ СОХРАНЕНИЕ
// ==========================================
void FileManager::saveToFile(const PharmacyWarehouse& warehouse, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        logError("Cannot open file for writing: " + filename);
        throw runtime_error("Could not open file for writing: " + filename);
    }

    logAction("Saving warehouse to " + filename);

    out << "WAREHOUSE:" << warehouse.getName() << "\n";
    const auto& meds = warehouse.getMedicines();
    out << "COUNT:" << meds.size() << "\n";

    for (size_t i = 0; i < meds.size(); ++i) {
        auto med = meds.get(i);
        string type = med->getType();

        out << "TYPE:" << type << "\n";
        out << "NAME:" << med->getName() << "\n";
        out << "MANUF:" << med->getManufacturer() << "\n";
        out << "SERIES:" << med->getSeries() << "\n";
        out << "EXP:" << med->getExpiryDate() << "\n";
        out << "PACKS:" << med->getPacks() << "\n";
        out << "CAT:" << med->getCategory() << "\n";
        out << "TEMP:" << med->getTemperature() << "\n";

        // Высокоуровневая логика: выбираем нужную функцию
        if (type == "Refrigerated Medicine") saveRefrigerated(out, med);
        else if (type == "Ointment Medicine") saveOintment(out, med);
        else if (type == "Liquid Medicine") saveLiquid(out, med);

        out << "---\n";
    }

    out.close();
    logAction("Warehouse saved successfully to " + filename);
}

// ==========================================
// ЗАГРУЗКА
// ==========================================
void FileManager::loadFromFile(PharmacyWarehouse& warehouse, const string& filename) {
    ifstream in(filename);
    if (!in.is_open()) {
        logError("Cannot open file for reading: " + filename);
        throw runtime_error("Could not open file for reading: " + filename);
    }

    logAction("Loading warehouse from " + filename);

    // Проверка корректности файла: первая строка должна быть WAREHOUSE:
    string header;
    if (!getline(in, header) || header.find("WAREHOUSE:") != 0) {
        logError("File is corrupted: missing WAREHOUSE header in " + filename);
        throw runtime_error("File is corrupted: missing WAREHOUSE header");
    }

    string countLine;
    if (!getline(in, countLine) || countLine.find("COUNT:") != 0) {
        logError("File is corrupted: missing COUNT header in " + filename);
        throw runtime_error("File is corrupted: missing COUNT header");
    }

    warehouse.clear();

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;

        if (line.find("TYPE:") == 0) {
            string type = line.substr(5);
            map<string, string> fields;

            while (getline(in, line) && line != "---") {
                auto pos = line.find(':');
                if (pos != string::npos) {
                    fields[line.substr(0, pos)] = line.substr(pos + 1);
                }
            }

            try {
                if (type == "Refrigerated Medicine") {
                    RefrigeratedInfo info{
                        fields["NAME"], fields["MANUF"], fields["SERIES"],
                        fields["EXP"], fields["CAT"], stoi(fields["PACKS"]),
                        stod(fields["TEMP"]), fields["OPEN_DATE"],
                        stoi(fields["SHELF_LIFE"])
                    };
                    warehouse.addMedicine(make_shared<RefrigeratedMedicine>(info));
                } else if (type == "Ointment Medicine") {
                    OintmentInfo info{
                        fields["NAME"], fields["MANUF"], fields["SERIES"],
                        fields["EXP"], fields["CAT"], stoi(fields["PACKS"]),
                        stod(fields["TEMP"]), stod(fields["VISCOSITY"])
                    };
                    warehouse.addMedicine(make_shared<OintmentMedicine>(info));
                } else if (type == "Liquid Medicine") {
                    LiquidInfo info{
                        fields["NAME"], fields["MANUF"], fields["SERIES"],
                        fields["EXP"], fields["CAT"], stoi(fields["PACKS"]),
                        stod(fields["TEMP"]), fields["USAGE_TYPE"]
                    };
                    warehouse.addMedicine(make_shared<LiquidMedicine>(info));
                }
            } catch (const OverflowError& e) {
                logError("Overflow while loading: " + string(e.what()));
                cout << "  [SKIP] Overflow: " << e.what() << "\n";
            } catch (const InvalidDataError& e) {
                logError("Invalid data while loading: " + string(e.what()));
                cout << "  [SKIP] Invalid data: " << e.what() << "\n";
            } catch (const exception& e) {
                logError("Error loading medicine: " + string(e.what()));
                cout << "  [SKIP] Error: " << e.what() << "\n";
            }
        }
    }

    in.close();
    logAction("Warehouse loaded successfully from " + filename);
}

// ==========================================
// ОТЧЁТ
// ==========================================
void FileManager::generateReport(const PharmacyWarehouse& warehouse, const string& filename) {
    ofstream out(filename);
    if (!out.is_open()) {
        logError("Cannot open report file: " + filename);
        throw runtime_error("Could not open file for report: " + filename);
    }

    logAction("Generating report " + filename);

    out << "================ PHARMACY WAREHOUSE REPORT ================\n\n";
    out << "Warehouse: " << warehouse.getName() << "\n";
    out << "Total items: " << warehouse.getMedicines().size() << "\n\n";
    out << "--- Medicines (with identifiers) ---\n";

    const auto& meds = warehouse.getMedicines();
    for (size_t i = 0; i < meds.size(); ++i) {
        auto m = meds.get(i);
        out << "[" << i + 1 << "] " << m->getType() << ": " << m->getName() << "\n";
        out << "    Series: " << m->getSeries() << "\n";
        out << "    Expiry: " << m->getExpiryDate() << "\n";
        out << "    Packs:  " << m->getPacks() << "\n";
        out << "    Advice: " << m->getActionAdvice() << "\n\n";
    }

    out.close();
    logAction("Report generated successfully: " + filename);
}