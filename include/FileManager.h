#pragma once
#include <string>
#include <map>
#include <memory>
#include <fstream>
#include "PharmacyWarehouse.h"

class FileManager {
public:
    static void saveToFile(const PharmacyWarehouse& warehouse, const std::string& filename);
    static void loadFromFile(PharmacyWarehouse& warehouse, const std::string& filename);
    static void generateReport(const PharmacyWarehouse& warehouse, const std::string& filename);
    static void logAction(const std::string& action, const std::string& filename = "log.txt");
    static void logError(const std::string& error, const std::string& filename = "log.txt");

private:
    static void saveRefrigerated(std::ofstream& out, const std::shared_ptr<Medicine>& med);
    static void saveOintment(std::ofstream& out, const std::shared_ptr<Medicine>& med);
    static void saveLiquid(std::ofstream& out, const std::shared_ptr<Medicine>& med);
};