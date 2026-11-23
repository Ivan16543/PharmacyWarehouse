#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <memory> // [ЛАБА 3] Для умных указателей
#include "Medicine.h"

class PharmacyWarehouse {
private:
    std::string warehouseName;
    // [ЛАБА 3] Храним указатели на базовый класс
    std::vector<std::shared_ptr<Medicine>> medicines;
    static const int MAX_CAPACITY = 100;

public:
    explicit PharmacyWarehouse(std::string_view name);

    std::string getName() const;
    int getCount() const;

    // [ЛАБА 3] Принимаем shared_ptr
    void addMedicine(std::shared_ptr<Medicine> m);
    std::shared_ptr<Medicine> findByName(std::string_view n);

    bool issueMedicine(std::string_view n, int count);
    void receiveMedicine(std::string_view n, int count);
    int removeExpired();

    void printStockReport() const;
    void printExpired() const;
    void printAvailable() const;

    PharmacyWarehouse& operator+=(std::shared_ptr<Medicine> med);
    PharmacyWarehouse& operator-=(std::shared_ptr<Medicine> med);
};