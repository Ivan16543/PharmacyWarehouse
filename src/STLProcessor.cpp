#include "../include/STLProcessor.h"
#include <algorithm>
#include <numeric>
#include <iterator>
#include <iostream>

using namespace std;

map<string, vector<shared_ptr<Medicine>>, less<>>
STLProcessor::groupByCategory(const PharmacyWarehouse& warehouse) {
    map<string, vector<shared_ptr<Medicine>>, less<>> groups;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        auto m = meds.get(i);
        groups[m->getCategory()].push_back(m);
    }
    return groups;
}

set<string, less<>> STLProcessor::getUniqueManufacturers(const PharmacyWarehouse& warehouse) {
    set<string, less<>> manufacturers;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        manufacturers.insert(meds.get(i)->getManufacturer());
    }
    return manufacturers;
}

vector<shared_ptr<Medicine>>
STLProcessor::sortByPacks(const PharmacyWarehouse& warehouse, bool ascending) {
    vector<shared_ptr<Medicine>> result;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        result.push_back(meds.get(i));
    }

    if (ascending) {
        sort(result.begin(), result.end(), [](const auto& a, const auto& b) { // NOSONAR
            return a->getPacks() < b->getPacks();
        });
    } else {
        sort(result.begin(), result.end(), [](const auto& a, const auto& b) { // NOSONAR
            return a->getPacks() > b->getPacks();
        });
    }
    return result;
}

vector<shared_ptr<Medicine>>
STLProcessor::findByMinPacks(const PharmacyWarehouse& warehouse, int minPacks) {
    vector<shared_ptr<Medicine>> source;
    vector<shared_ptr<Medicine>> result;
    const auto& meds = warehouse.getMedicines();

    for (size_t i = 0; i < meds.size(); ++i) {
        source.push_back(meds.get(i));
    }

    auto it = source.begin();
    while ((it = find_if(it, source.end(), [minPacks](const auto& m) {
        return m->getPacks() >= minPacks;
    })) != source.end()) {
        result.push_back(*it);
        ++it;
    }

    return result;
}

int STLProcessor::countByCategory(const PharmacyWarehouse& warehouse, string_view category) {
    const auto& meds = warehouse.getMedicines();
    vector<shared_ptr<Medicine>> source;

    for (size_t i = 0; i < meds.size(); ++i) {
        source.push_back(meds.get(i));
    }

    return static_cast<int>(count_if(source.begin(), source.end(), // NOSONAR
        [category](const auto& m) {
            return m->getCategory() == category;
        }));
}

pair<int, int> STLProcessor::getMinMaxPacks(const PharmacyWarehouse& warehouse) {
    const auto& meds = warehouse.getMedicines();
    if (meds.size() == 0) return {0, 0};

    vector<int> packs;
    for (size_t i = 0; i < meds.size(); ++i) {
        packs.push_back(meds.get(i)->getPacks());
    }

    auto minIt = min_element(packs.begin(), packs.end()); // NOSONAR
    auto maxIt = max_element(packs.begin(), packs.end()); // NOSONAR
    return {*minIt, *maxIt};
}

double STLProcessor::getAveragePacks(const PharmacyWarehouse& warehouse) {
    const auto& meds = warehouse.getMedicines();
    if (meds.size() == 0) return 0.0;

    int sum = 0;
    for (size_t i = 0; i < meds.size(); ++i) {
        sum += meds.get(i)->getPacks();
    }
    return static_cast<double>(sum) / static_cast<double>(meds.size());
}

list<shared_ptr<Medicine>>
STLProcessor::getExpiredList(const PharmacyWarehouse& warehouse) {
    const auto& meds = warehouse.getMedicines();
    vector<shared_ptr<Medicine>> source;

    for (size_t i = 0; i < meds.size(); ++i) {
        source.push_back(meds.get(i));
    }

    list<shared_ptr<Medicine>> expired;
    copy_if(source.begin(), source.end(), back_inserter(expired), // NOSONAR
        [](const auto& m) {
            return m->isExpired();
        });

    return expired;
}