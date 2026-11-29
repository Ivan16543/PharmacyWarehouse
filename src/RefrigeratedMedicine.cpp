#include "../include/RefrigeratedMedicine.h"
#include <iostream>
#include <chrono>
#include <ctime>
#include <sstream>
#include <iomanip>

using namespace std;

// Вспомогательная функция для получения текущей даты
static long getCurrentDateKey() {
    auto now = chrono::system_clock::now();
    time_t t = chrono::system_clock::to_time_t(now);
    struct tm tm_buf;
    localtime_s(&tm_buf, &t);
    return (tm_buf.tm_year + 1900) * 10000L + (tm_buf.tm_mon + 1) * 100L + tm_buf.tm_mday;
}

// Вспомогательная функция для перевода строки "ДД.ММ.ГГГГ" в число
static long parseDateKey(string_view d) {
    if (d.size() != 10 || d[2] != '.' || d[5] != '.') return 0;
    int day   = stoi(string(d.substr(0, 2)));
    int month = stoi(string(d.substr(3, 2)));
    int year  = stoi(string(d.substr(6, 4)));
    return year * 10000L + month * 100L + day;
}

RefrigeratedMedicine::RefrigeratedMedicine(const RefrigeratedInfo& info)
    : Medicine(info.name, info.manuf, info.serie, info.exp, info.packs, info.cat, info.temp), 
      openingDate(info.openingDate), shelfLifeDays(info.shelfLifeDays) {}

void RefrigeratedMedicine::setOpeningDate(string_view date) { openingDate = date; }
void RefrigeratedMedicine::setShelfLife(int days) { shelfLifeDays = days; }

bool RefrigeratedMedicine::isUsableAfterOpening() const {
    if (openingDate == "No" || openingDate.empty()) return true; // Не вскрыт
    long openKey = parseDateKey(openingDate);
    long currentKey = getCurrentDateKey();
    long expiredKey = openKey + shelfLifeDays;
    return currentKey <= expiredKey;
}

void RefrigeratedMedicine::printInfo() const {
    Medicine::printInfo();
    cout << "  [REFRIGERATED] Opened: " << openingDate 
         << ", Shelf life after opening: " << shelfLifeDays << " days\n";
    if (!isUsableAfterOpening()) {
        cout << "  [WARNING] Cannot be used! Expired after opening.\n";
    } else {
        cout << "  [OK] Can be used.\n";
    }
}