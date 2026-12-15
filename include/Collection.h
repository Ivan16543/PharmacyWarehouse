#pragma once
#include <vector>
#include <iostream>
#include <string>

#include "../exceptions/IndexError.h"
#include "../exceptions/NotFoundError.h"
#include "../exceptions/EmptyCollectionError.h"

template <typename T>
class Collection {
private:
    std::vector<T> items;

public:
    void add(const T& item) {
        items.push_back(item);
    }

    void removeAt(size_t index) {
        if (index >= items.size()) {
            throw IndexError("Index out of range");
        }
        items.erase(items.begin() + index);
    }

    const T& get(size_t index) const {
        if (index >= items.size()) {
            throw IndexError("Index out of range");
        }
        return items[index];
    }

    template <typename Predicate>
    const T* find(Predicate condition) const {
        for (size_t i = 0; i < items.size(); ++i) {
            if (condition(items[i])) {
                return &items[i]; 
            }
        }
        throw NotFoundError("Item not found by criteria");
    }

    const T& first() const {
        if (items.empty()) {
            throw EmptyCollectionError("Collection is empty");
        }
        return items[0];
    }

    size_t size() const { 
        return items.size(); 
    }

    void clear() { 
        items.clear(); 
    }
    
    void print() const {
        if (items.empty()) { 
            std::cout << "  Collection is empty.\n"; 
            return; 
        }
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << "  [" << i << "] " << items[i] << "\n";
        }
    }
};