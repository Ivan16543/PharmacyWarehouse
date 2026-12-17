#pragma once
#include <string>
#include <string_view>
#include <memory>
#include "Medicine.h"
#include "Collection.h" 
#include "../exceptions/OverflowError.h"
#include "../exceptions/NotFoundError.h"

class PharmacyWarehouse {
private:
    std::string warehouseName;
    Collection<std::shared_ptr<Medicine>> medicines; 
    static const int MAX_CAPACITY = 100;

public:
    explicit PharmacyWarehouse(std::string_view name);

    std::string getName() const;
    int getCount() const;

    void addMedicine(std::shared_ptr<Medicine> m);
    std::shared_ptr<Medicine> findByName(std::string_view n);

    bool issueMedicine(std::string_view n, int count);
    void receiveMedicine(std::string_view n, int count);
    int removeExpired();

    void clear() { medicines.clear(); }

    void printStockReport() const;
    void printExpired() const;
    void printAvailable() const;

    PharmacyWarehouse& operator+=(std::shared_ptr<Medicine> med);
    PharmacyWarehouse& operator-=(std::shared_ptr<Medicine> med);

    const Collection<std::shared_ptr<Medicine>>& getMedicines() const { return medicines; }
};