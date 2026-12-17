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
    // 1. Группировка препаратов по категориям (map)
    static std::map<std::string, std::vector<std::shared_ptr<Medicine>>>
        groupByCategory(const PharmacyWarehouse& warehouse);

    // 2. Уникальные производители (set)
    static std::set<std::string>
        getUniqueManufacturers(const PharmacyWarehouse& warehouse);

    // 3. Сортировка препаратов по количеству упаковок (vector + sort)
    static std::vector<std::shared_ptr<Medicine>>
        sortByPacks(const PharmacyWarehouse& warehouse, bool ascending = true);

    // 4. Поиск препаратов по критерию (find_if)
    static std::vector<std::shared_ptr<Medicine>>
        findByMinPacks(const PharmacyWarehouse& warehouse, int minPacks);

    // 5. Подсчёт количества препаратов с определённой категорией (count_if)
    static int countByCategory(const PharmacyWarehouse& warehouse, std::string_view category);

    // 6. Минимальное и максимальное количество упаковок (min_element, max_element)
    static std::pair<int, int>
        getMinMaxPacks(const PharmacyWarehouse& warehouse);

    // 7. Статистика: среднее количество упаковок (accumulate / for_each)
    static double getAveragePacks(const PharmacyWarehouse& warehouse);

    // 8. Список просроченных препаратов (list)
    static std::list<std::shared_ptr<Medicine>>
        getExpiredList(const PharmacyWarehouse& warehouse);

    // 9. Вывод всех операций (демонстрация)
    static void demonstrateSTL(const PharmacyWarehouse& warehouse);
};