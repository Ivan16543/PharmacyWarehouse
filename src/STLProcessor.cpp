#include "../include/STLProcessor.h"
#include "../include/RefrigeratedMedicine.h"
#include "../include/OintmentMedicine.h"
#include "../include/LiquidMedicine.h"
#include <algorithm>
#include <numeric>
#include <iostream>
#include <map>
#include <set>
#include <list>
#include <iterator>

using namespace std;

// 1. Группировка по категориям (map)
map<string, vector<shared_ptr<Medicine>>>
STLProcessor::groupByCategory(const PharmacyWarehouse& warehouse) {
    map<string, vector<shared_ptr<Medicine>>> groups;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        auto m = meds.get(i);
        groups[m->getCategory()].push_back(m);
    }
    return groups;
}

// 2. Уникальные производители (set)
set<string> STLProcessor::getUniqueManufacturers(const PharmacyWarehouse& warehouse) {
    set<string> manufacturers;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        manufacturers.insert(meds.get(i)->getManufacturer());
    }
    return manufacturers;
}

// 3. Сортировка по количеству упаковок (sort + лямбда)
vector<shared_ptr<Medicine>>
STLProcessor::sortByPacks(const PharmacyWarehouse& warehouse, bool ascending) {
    vector<shared_ptr<Medicine>> result;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        result.push_back(meds.get(i));
    }

    if (ascending) {
        sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
            return a->getPacks() < b->getPacks();
        });
    } else {
        sort(result.begin(), result.end(), [](const auto& a, const auto& b) {
            return a->getPacks() > b->getPacks();
        });
    }
    return result;
}

// 4. Поиск по критерию (find_if)
vector<shared_ptr<Medicine>>
STLProcessor::findByMinPacks(const PharmacyWarehouse& warehouse, int minPacks) {
    vector<shared_ptr<Medicine>> source;
    vector<shared_ptr<Medicine>> result;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        source.push_back(meds.get(i));
    }

    // Используем find_if в цикле (каждый раз ищем следующий подходящий)
    auto it = source.begin();
    while ((it = find_if(it, source.end(), [minPacks](const auto& m) {
        return m->getPacks() >= minPacks;
    })) != source.end()) {
        result.push_back(*it);
        ++it;
    }

    return result;
}

// 5. Подсчёт по категории (count_if)
int STLProcessor::countByCategory(const PharmacyWarehouse& warehouse, string_view category) {
    const auto& meds = warehouse.getMedicines();
    vector<shared_ptr<Medicine>> source;

    for (size_t i = 0; i < meds.size(); ++i) {
        source.push_back(meds.get(i));
    }

    return static_cast<int>(count_if(source.begin(), source.end(),
        [category](const auto& m) {
            return m->getCategory() == category;
        }));
}

// 6. Мин/макс количество упаковок (minmax_element)
pair<int, int> STLProcessor::getMinMaxPacks(const PharmacyWarehouse& warehouse) {
    const auto& meds = warehouse.getMedicines();
    if (meds.size() == 0) return {0, 0};

    vector<int> packs;
    for (size_t i = 0; i < meds.size(); ++i) {
        packs.push_back(meds.get(i)->getPacks());
    }

    auto [minIt, maxIt] = minmax_element(packs.begin(), packs.end());
    return {*minIt, *maxIt};
}

// 7. Среднее количество упаковок (accumulate)
double STLProcessor::getAveragePacks(const PharmacyWarehouse& warehouse) {
    const auto& meds = warehouse.getMedicines();
    if (meds.size() == 0) return 0.0;

    int sum = 0;
    for (size_t i = 0; i < meds.size(); ++i) {
        sum += meds.get(i)->getPacks();
    }
    return static_cast<double>(sum) / static_cast<double>(meds.size());
}

// 8. Список просроченных (list + copy_if)
list<shared_ptr<Medicine>>
STLProcessor::getExpiredList(const PharmacyWarehouse& warehouse) {
    const auto& meds = warehouse.getMedicines();
    vector<shared_ptr<Medicine>> source;

    for (size_t i = 0; i < meds.size(); ++i) {
        source.push_back(meds.get(i));
    }

    list<shared_ptr<Medicine>> expired;
    copy_if(source.begin(), source.end(), back_inserter(expired),
        [](const auto& m) {
            return m->isExpired();
        });

    return expired;
}