#pragma once
#include <stdexcept>
#include "Collection.h"

// Sonar fix: создано собственное исключение
class CollectionError : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

template <typename T, typename Predicate>
const T& findFirstByCriteria(const Collection<T>& collection, Predicate condition) {
    for (size_t i = 0; i < collection.size(); ++i) {
        const T& item = collection.get(i);
        if (condition(item)) {
            return item;
        }
    }
    throw CollectionError("Item not found by criteria");
}