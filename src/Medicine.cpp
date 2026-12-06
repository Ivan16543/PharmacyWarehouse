#include "../include/Medicine.h"
#include "../include/InvalidDataError.h"
#include "../include/ExpiredError.h"

#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <iostream>

using namespace std;

// Вспомогательная функция получения текущей даты
static string currentDate() {
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    struct tm tm_buf;
    localtime_s(&tm_buf, &t);
    ostringstream oss;
    oss << put_time(&tm_buf, "%d.%m.%Y");
    return oss.str();
}

// Вспомогательная функция перевода даты в число
static long dateToKey(string_view d) {
    if (d.size() != 10 || d[2] != '.' || d[5] != '.')
        throw InvalidDataError("Invalid date format: " + string(d));
    int day   = stoi(string(d.substr(0, 2)));
    int month = stoi(string(d.substr(3, 2)));
    int year  = stoi(string(d.substr(6, 4)));
    return year * 10000L + month * 100L + day;
}

// Конструкторы
Medicine::Medicine()
    : name("Unknown"), manufacturer("Unknown"), series("0000"), 
      expiryDate("01.01.2000"), packs(0), category("regular"), temperature(20.0) {}

Medicine::Medicine(string_view n, string_view m, string_view s, string_view exp, int p, string_view cat, double temp)
    : name(n), manufacturer(m), series(s), expiryDate(exp), packs(p), category(cat), temperature(temp) {
    
    // Заменили MedicineError на InvalidDataError
    if (p < 0) 
        throw InvalidDataError("Number of packs cannot be negative");
    if (temp < -30.0 || temp > 30.0) 
        throw InvalidDataError("Invalid storage temperature");
        
    dateToKey(exp); 
}

// Геттеры
string Medicine::getName() const { return name; }
string Medicine::getManufacturer() const { return manufacturer; }
string Medicine::getSeries() const { return series; }
string Medicine::getExpiryDate() const { return expiryDate; }
int Medicine::getPacks() const { return packs; }
string Medicine::getCategory() const { return category; }
double Medicine::getTemperature() const { return temperature; }

// Сеттеры
void Medicine::setName(string_view n) { name = n; }
void Medicine::setManufacturer(string_view m) { manufacturer = m; }
void Medicine::setSeries(string_view s) { series = s; }
void Medicine::setCategory(string_view c) { category = c; }
void Medicine::setPacks(int p) { packs = p; }
void Medicine::setExpiryDate(string_view exp) { dateToKey(exp); expiryDate = exp; }
void Medicine::setTemperature(double t) { temperature = t; }

// Проверка на просрочку
bool Medicine::isExpired() const { 
    return dateToKey(expiryDate) < dateToKey(currentDate()); 
}

// Вывод информации
void Medicine::printInfo() const {
    cout << "  Name:           " << name << "\n";
    cout << "  Type:           " << getType() << "\n";
    cout << "  Manufacturer:   " << manufacturer << "\n";
    cout << "  Series:         " << series << "\n";
    cout << "  Expiry Date:    " << expiryDate << (isExpired() ? " [EXPIRED]" : " [VALID]") << "\n";
    cout << "  Packs:          " << packs << "\n";
}

// Выдача препарата (с проверками)
bool Medicine::issue(int count) {
    // Заменили MedicineError на ExpiredError
    if (isExpired()) 
        throw ExpiredError("Cannot issue expired medicine: " + name);
    
    // Заменили MedicineError на InvalidDataError
    if (count <= 0) 
        throw InvalidDataError("Issue count must be > 0");
    if (count > packs) 
        throw InvalidDataError("Not enough packs in stock: " + name);
        
    packs -= count;
    return true;
}

// Прием препарата
void Medicine::receive(int count) {
    // Заменили MedicineError на InvalidDataError
    if (count <= 0) 
        throw InvalidDataError("Receive count must be > 0");
    packs += count;
}

// Операторы сравнения из 2 лабы
bool Medicine::operator==(const Medicine& other) const { return series == other.series; }
bool Medicine::operator<(const Medicine& other) const { return packs < other.packs; }
bool Medicine::operator>(const Medicine& other) const { return packs > other.packs; }