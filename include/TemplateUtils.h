#pragma once
#include "Collection.h"

template <typename T, typename Predicate>
const T& findFirstByCriteria(const Collection<T>& collection, Predicate condition) {
    for (size_t i = 0; i < collection.size(); ++i) {
        const T& item = collection.get(i);
        if (condition(item)) return item;
    }
    throw NotFoundError("Item not found");
}