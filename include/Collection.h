#pragma once
#include <vector>
#include <stdexcept>
#include <iostream>
#include <string>

template <typename T>
class Collection {
private:
    std::vector<T> items;

public:
    // 1. Добавление объекта
    void add(const T& item) {
        items.push_back(item);
    }

    // 2. Удаление объекта по индексу
    void removeAt(size_t index) {
        if (index >= items.size()) {
            throw std::out_of_range("Index out of range");
        }
        items.erase(items.begin() + index);
    }

    // 3. Получение объекта по индексу
    T& get(size_t index) {
        if (index >= items.size()) {
            throw std::out_of_range("Index out of range");
        }
        return items[index];
    }

    // 4. Получение количества элементов
    size_t size() const {
        return items.size();
    }

    // 5. Очистка коллекции
    void clear() {
        items.clear();
    }

    // 6. Вывод содержимого (требует, чтобы у типа T был перегружен оператор <<)
    void print() const {
        if (items.empty()) {
            std::cout << "  Collection is empty.\n";
            return;
        }
        for (size_t i = 0; i < items.size(); ++i) {
            std::cout << "  [" << i << "] " << items[i] << "\n";
        }
    }

    // 7. Поиск объекта по значению (требует оператор ==)
    int find(const T& item) const {
        for (size_t i = 0; i < items.size(); ++i) {
            if (items[i] == item) return static_cast<int>(i);
        }
        return -1; // Не найдено
    }
};