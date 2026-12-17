#pragma once
#include <string>
#include "PharmacyWarehouse.h"

class FileManager {
public:
    // Высокоуровневое сохранение всего склада
    static void saveToFile(const PharmacyWarehouse& warehouse, const std::string& filename);

    // Загрузка склада из файла
    static void loadFromFile(PharmacyWarehouse& warehouse, const std::string& filename);

    // Отчёт по текущему состоянию
    static void generateReport(const PharmacyWarehouse& warehouse, const std::string& filename);

    // Логирование
    static void logAction(const std::string& action, const std::string& filename = "log.txt");
    static void logError(const std::string& error, const std::string& filename = "log.txt");

private:
    // Низкоуровневые функции сохранения конкретных типов
    static void saveRefrigerated(std::ofstream& out, const std::shared_ptr<Medicine>& med);
    static void saveOintment(std::ofstream& out, const std::shared_ptr<Medicine>& med);
    static void saveLiquid(std::ofstream& out, const std::shared_ptr<Medicine>& med);
};