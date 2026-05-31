#include "warehouse.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cctype>

using namespace std;

// Конструктор: инициализирует ВСЕ ячейки склада (2 зоны * 15 стеллажей * 3 секции * 5 полок)
Warehouse::Warehouse() {
    for (char zone : {'A', 'B'}) {
        for (int rack = 1; rack <= RACKS_PER_ZONE; rack++) {
            for (int section = 1; section <= SECTIONS_PER_RACK; section++) {
                for (int shelf = 1; shelf <= SHELVES_PER_SECTION; shelf++) {
                    CellAddress addr{zone, rack, section, shelf};
                    storage[addressToString(addr)] = Cell{"", 0};
                }
            }
        }
    }
}

// Преобразует структуру адреса в строку формата "A1739"
string Warehouse::addressToString(const CellAddress& addr) const {
    stringstream ss;
    ss << addr.zone << addr.rack << addr.section << addr.shelf;
    return ss.str();
}

// Разбирает строку "A1739" на составляющие: зона, стеллаж, секция, полка
bool Warehouse::parseAddress(const string& addrStr, CellAddress& addr) const {
    if (addrStr.length() < 4) return false;
    addr.zone = toupper(addrStr[0]);
    if (addr.zone != 'A' && addr.zone != 'B') return false;
    
    string numPart = addrStr.substr(1);
    if (numPart.length() != 4) return false;
    
    addr.rack = stoi(numPart.substr(0, 2));
    addr.section = stoi(numPart.substr(2, 1));
    addr.shelf = stoi(numPart.substr(3, 1));
    
    return isValidAddress(addr);
}

// Проверяет, что адрес в пределах допустимых значений
bool Warehouse::isValidAddress(const CellAddress& addr) const {
    return (addr.zone == 'A' || addr.zone == 'B') &&
           addr.rack >= 1 && addr.rack <= RACKS_PER_ZONE &&
           addr.section >= 1 && addr.section <= SECTIONS_PER_RACK &&
           addr.shelf >= 1 && addr.shelf <= SHELVES_PER_SECTION;
}

// Возвращает общее количество ячеек на складе
int Warehouse::getTotalCells() const {
    return 2 * RACKS_PER_ZONE * SECTIONS_PER_RACK * SHELVES_PER_SECTION;
}

// ЛОГИКА ADD: проверка на занятость, на превышение 10 единиц, добавление товара
bool Warehouse::addProduct(const string& productName, int quantity, 
                           const string& addressStr, string& errorMsg) {
    CellAddress addr;
    if (!parseAddress(addressStr, addr)) {
        errorMsg = "Ошибка: неверный формат адреса!";
        return false;
    }
    
    if (quantity <= 0 || quantity > MAX_QTY_PER_CELL) {
        errorMsg = "Ошибка: количество должно быть от 1 до " + to_string(MAX_QTY_PER_CELL);
        return false;
    }
    
    string key = addressToString(addr);
    Cell& cell = storage[key];
    
    // Если ячейка занята другим товаром
    if (!cell.isEmpty() && cell.productName != productName) {
        errorMsg = "Ошибка: ячейка " + addressStr + " занята товаром \"" + cell.productName + "\"";
        return false;
    }
    
    // Если добавление превысит лимит
    if (cell.quantity + quantity > MAX_QTY_PER_CELL) {
        errorMsg = "Ошибка: в ячейке " + addressStr + " недостаточно места (макс. 10 ед.)";
        return false;
    }
    
    cell.productName = productName;
    cell.quantity += quantity;
    return true;
}

// ЛОГИКА REMOVE: проверка наличия товара, достаточности количества, списание
bool Warehouse::removeProduct(const string& productName, int quantity,
                              const string& addressStr, string& errorMsg) {
    CellAddress addr;
    if (!parseAddress(addressStr, addr)) {
        errorMsg = "Ошибка: неверный формат адреса!";
        return false;
    }
    
    string key = addressToString(addr);
    Cell& cell = storage[key];
    
    if (cell.isEmpty()) {
        errorMsg = "Ошибка: ячейка " + addressStr + " пуста";
        return false;
    }
    
    if (cell.productName != productName) {
        errorMsg = "Ошибка: в ячейке " + addressStr + " другой товар";
        return false;
    }
    
    if (cell.quantity < quantity) {
        errorMsg = "Ошибка: в ячейке только " + to_string(cell.quantity) + " ед., невозможно удалить " + to_string(quantity);
        return false;
    }
    
    cell.quantity -= quantity;
    // Если количество стало 0 - ячейка освобождается
    if (cell.quantity == 0) {
        cell.productName = "";
    }
    return true;
}

// Вычисляет процент занятых ячеек на всем складе
double Warehouse::getTotalLoadPercentage() const {
    int occupied = 0;
    for (const auto& pair : storage) {
        if (!pair.second.isEmpty()) occupied++;
    }
    return (static_cast<double>(occupied) / getTotalCells()) * 100.0;
}

// Вычисляет процент занятых ячеек в конкретной зоне (A или B)
double Warehouse::getZoneLoadPercentage(char zone) const {
    int totalInZone = RACKS_PER_ZONE * SECTIONS_PER_RACK * SHELVES_PER_SECTION;
    int occupiedInZone = 0;
    
    for (const auto& pair : storage) {
        if (pair.first[0] == zone && !pair.second.isEmpty()) {
            occupiedInZone++;
        }
    }
    return (static_cast<double>(occupiedInZone) / totalInZone) * 100.0;
}

// Выводит все НЕпустые ячейки с их содержимым
void Warehouse::printOccupiedCells() const {
    cout << "\n--- Занятые ячейки ---\n";
    bool hasOccupied = false;
    for (const auto& pair : storage) {
        if (!pair.second.isEmpty()) {
            hasOccupied = true;
            cout << "  " << pair.first << " : " << pair.second.productName 
                 << " (" << pair.second.quantity << " ед.)\n";
        }
    }
    if (!hasOccupied) cout << "  (нет занятых ячеек)\n";
}

// Выводит список ПУСТЫХ ячеек (ограниченно, чтобы не заспамить)
void Warehouse::printEmptyCells() const {
    cout << "\n--- Пустые ячейки ---\n";
    int count = 0;
    for (const auto& pair : storage) {
        if (pair.second.isEmpty()) {
            cout << "  " << pair.first;
            count++;
            if (count % 15 == 0) cout << "\n";
            if (count >= 30) {
                cout << "\n  ... и ещё " << (getTotalCells() - 30) << " пустых ячеек\n";
                break;
            }
        }
    }
    if (count == 0) cout << "  (нет пустых ячеек)\n";
    else if (count < getTotalCells()) cout << "\n";
}

// Главный метод INFO: выводит всё структурированно
void Warehouse::printInfo() const {
    cout << fixed << setprecision(2);
    cout << "\n========== СОСТОЯНИЕ СКЛАДА ==========\n";
    cout << "Общая загрузка: " << getTotalLoadPercentage() << "%\n";
    cout << "\n--- Загрузка по зонам ---\n";
    cout << "  Зона A: " << getZoneLoadPercentage('A') << "%\n";
    cout << "  Зона B: " << getZoneLoadPercentage('B') << "%\n";
    
    printOccupiedCells();
    printEmptyCells();
    cout << "=======================================\n";
}