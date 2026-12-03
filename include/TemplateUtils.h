#pragma once
#include <vector>
#include <stdexcept>
#include "Collection.h"

// Универсальная функция поиска по критерию (лямбда-выражению)
template <typename T, typename Predicate>
T findFirstByCriteria(const Collection<T>& collection, Predicate condition) {
    for (size_t i = 0; i < collection.size(); ++i) {
        // Извлекаем элемент (используем get, который возвращает ссылку)
        T item = const_cast<Collection<T>&>(collection).get(i);
        if (condition(item)) {
            return item;
        }
    }
    throw std::runtime_error("Item not found by criteria");
}