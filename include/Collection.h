#pragma once
#include <vector>
#include <stdexcept>
#include <iostream>

template <typename T>
class Collection {
private:
    std::vector<T> items;

public:
    void add(const T& item) {
        items.push_back(item);
    }

    void removeAt(size_t index) {
        if (index >= items.size()) throw std::out_of_range("Index out of range");
        items.erase(items.begin() + index);
    }

    const T& get(size_t index) const {
        if (index >= items.size()) throw std::out_of_range("Index out of range");
        return items[index];
    }

    size_t size() const { return items.size(); }
    void clear() { items.clear(); }
    
    void print() const {
        if (items.empty()) { std::cout << "  Collection is empty.\n"; return; }
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << "  [" << i << "] " << items[i] << "\n";
        }
    }

    int find(const T& item) const {
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] == item) return static_cast<int>(i);
        }
        return -1;
    }
};