#include "../include/FileManager.h"
#include "../include/RefrigeratedMedicine.h"
#include "../include/OintmentMedicine.h"
#include "../include/LiquidMedicine.h"
#include "../exceptions/InvalidDataError.h"
#include "../exceptions/NotFoundError.h"
#include "../exceptions/OverflowError.h"
#include "../exceptions/PharmacyException.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <map>

using namespace std;

// ==========================================
// ВСПОМОГАТЕЛЬНАЯ ФУНКЦИЯ ДЛЯ ВРЕМЕНИ
// ==========================================
static string getCurrentTime() {
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    struct tm tm_buf;
    localtime_s(&tm_buf, &t);
    ostringstream oss;
    oss << put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

// ==========================================
// ЛОГИРОВАНИЕ
// ==========================================
void FileManager::logAction(string_view action, string_view filename) {
    ofstream file{string(filename), ios::app};
    if (file.is_open()) {
        file << "[" << getCurrentTime() << "] " << action << "\n";
        file.close();
    }
}

void FileManager::logError(string_view error, string_view filename) {
    ofstream file{string(filename), ios::app};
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
void FileManager::saveToFile(const PharmacyWarehouse& warehouse, string_view filename) {
    ofstream out{string(filename)};
    if (!out.is_open()) {
        logError("Cannot open file for writing: " + string(filename));
        throw PharmacyException("Could not open file for writing: " + string(filename));
    }

    logAction("Saving warehouse to " + string(filename));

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

        if (type == "Refrigerated Medicine") saveRefrigerated(out, med);
        else if (type == "Ointment Medicine") saveOintment(out, med);
        else if (type == "Liquid Medicine") saveLiquid(out, med);

        out << "---\n";
    }

    out.close();
    logAction("Warehouse saved successfully to " + string(filename));
}

// ==========================================
// ПРОВЕРКА ЗАГОЛОВКА ФАЙЛА
// ==========================================
static void checkHeader(ifstream& in, string_view filename) {
    if (string header; !getline(in, header) || header.find("WAREHOUSE:") != 0) {
        FileManager::logError("File is corrupted: missing WAREHOUSE header in " + string(filename));
        throw PharmacyException("File is corrupted: missing WAREHOUSE header");
    }

    if (string countLine; !getline(in, countLine) || countLine.find("COUNT:") != 0) {
        FileManager::logError("File is corrupted: missing COUNT header in " + string(filename));
        throw PharmacyException("File is corrupted: missing COUNT header");
    }
}

// ==========================================
// ЗАГРУЗКА ОДНОГО ПРЕПАРАТА
// ==========================================
static void loadMedicine(PharmacyWarehouse& warehouse, string_view type,
                         const map<string, string, less<>>& fields) {
    try {
        if (type == "Refrigerated Medicine") {
            RefrigeratedInfo info{
                fields.at("NAME"), fields.at("MANUF"), fields.at("SERIES"),
                fields.at("EXP"), fields.at("CAT"), stoi(fields.at("PACKS")),
                stod(fields.at("TEMP")), fields.at("OPEN_DATE"),
                stoi(fields.at("SHELF_LIFE"))
            };
            warehouse.addMedicine(make_shared<RefrigeratedMedicine>(info));
        } else if (type == "Ointment Medicine") {
            OintmentInfo info{
                fields.at("NAME"), fields.at("MANUF"), fields.at("SERIES"),
                fields.at("EXP"), fields.at("CAT"), stoi(fields.at("PACKS")),
                stod(fields.at("TEMP")), stod(fields.at("VISCOSITY"))
            };
            warehouse.addMedicine(make_shared<OintmentMedicine>(info));
        } else if (type == "Liquid Medicine") {
            LiquidInfo info{
                fields.at("NAME"), fields.at("MANUF"), fields.at("SERIES"),
                fields.at("EXP"), fields.at("CAT"), stoi(fields.at("PACKS")),
                stod(fields.at("TEMP")), fields.at("USAGE_TYPE")
            };
            warehouse.addMedicine(make_shared<LiquidMedicine>(info));
        }
    } catch (const OverflowError& e) {
        FileManager::logError("Overflow while loading: " + string(e.what()));
        cout << "  [SKIP] Overflow: " << e.what() << "\n";
    } catch (const InvalidDataError& e) {
        FileManager::logError("Invalid data while loading: " + string(e.what()));
        cout << "  [SKIP] Invalid data: " << e.what() << "\n";
    } catch (const PharmacyException& e) {
        FileManager::logError("Error loading medicine: " + string(e.what()));
        cout << "  [SKIP] Error: " << e.what() << "\n";
    }
}

// ==========================================
// ЗАГРУЗКА ИЗ ФАЙЛА
// ==========================================
void FileManager::loadFromFile(PharmacyWarehouse& warehouse, string_view filename) {
    ifstream in{string(filename)};
    if (!in.is_open()) {
        logError("Cannot open file for reading: " + string(filename));
        throw PharmacyException("Could not open file for reading: " + string(filename));
    }

    logAction("Loading warehouse from " + string(filename));

    checkHeader(in, filename);

    warehouse.clear();

    string line;
    while (getline(in, line)) {
        if (line.empty() || line.find("TYPE:") != 0) continue;

        string type = line.substr(5);
        map<string, string, less<>> fields;

        while (getline(in, line) && line != "---") {
            auto pos = line.find(':');
            if (pos != string::npos) {
                fields[line.substr(0, pos)] = line.substr(pos + 1);
            }
        }

        loadMedicine(warehouse, type, fields);
    }

    in.close();
    logAction("Warehouse loaded successfully from " + string(filename));
}

// ==========================================
// ОТЧЁТ
// ==========================================
void FileManager::generateReport(const PharmacyWarehouse& warehouse, string_view filename) {
    ofstream out{string(filename)};
    if (!out.is_open()) {
        logError("Cannot open report file: " + string(filename));
        throw PharmacyException("Could not open file for report: " + string(filename));
    }

    logAction("Generating report " + string(filename));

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
    logAction("Report generated successfully: " + string(filename));
}