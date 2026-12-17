#pragma once
#include <string>
#include <string_view>
#include <map>
#include <memory>
#include <fstream>
#include "PharmacyWarehouse.h"

class FileManager {
public:
    static void saveToFile(const PharmacyWarehouse& warehouse, std::string_view filename);
    static void loadFromFile(PharmacyWarehouse& warehouse, std::string_view filename);
    static void generateReport(const PharmacyWarehouse& warehouse, std::string_view filename);

    static void logAction(std::string_view action, std::string_view filename = "log.txt");
    static void logError(std::string_view error, std::string_view filename = "log.txt");

private:
    static void saveRefrigerated(std::ofstream& out, const std::shared_ptr<Medicine>& med);
    static void saveOintment(std::ofstream& out, const std::shared_ptr<Medicine>& med);
    static void saveLiquid(std::ofstream& out, const std::shared_ptr<Medicine>& med);
};