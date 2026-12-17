#pragma once
#include <vector>
#include <map>
#include <set>
#include <list>
#include <string>
#include <memory>
#include "PharmacyWarehouse.h"

class STLProcessor {
public:
    static std::map<std::string, std::vector<std::shared_ptr<Medicine>>, std::less<>>
        groupByCategory(const PharmacyWarehouse& warehouse);

    static std::set<std::string, std::less<>>
        getUniqueManufacturers(const PharmacyWarehouse& warehouse);

    static std::vector<std::shared_ptr<Medicine>>
        sortByPacks(const PharmacyWarehouse& warehouse, bool ascending = true);

    static std::vector<std::shared_ptr<Medicine>>
        findByMinPacks(const PharmacyWarehouse& warehouse, int minPacks);

    static int countByCategory(const PharmacyWarehouse& warehouse, std::string_view category);

    static std::pair<int, int>
        getMinMaxPacks(const PharmacyWarehouse& warehouse);

    static double getAveragePacks(const PharmacyWarehouse& warehouse);

    static std::list<std::shared_ptr<Medicine>>
        getExpiredList(const PharmacyWarehouse& warehouse);
};