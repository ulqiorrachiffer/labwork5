#ifndef WAREHOUSE_H
#define WAREHOUSE_H

#include <string>
#include <unordered_map>

// Структура адреса ячейки (формат: A1739)
struct CellAddress {
    char zone;      // зона: A или B
    int rack;       // стеллаж: 1-15
    int section;    // секция: 1-3
    int shelf;      // полка: 1-5
};

// Состояние одной ячейки
struct Cell {
    std::string productName;   // название товара (пусто = свободна)
    int quantity;              // количество: 0-10
    bool isEmpty() const { return quantity == 0; }
};

class Warehouse {
private:
    std::unordered_map<std::string, Cell> storage;  // ключ - адрес (A1739)
    
    // Константы конфигурации склада (по варианту: 2 зоны, 15 стеллажей, 3 секции, 5 полок)
    const int MAX_QTY_PER_CELL = 10;
    const int RACKS_PER_ZONE = 15;
    const int SECTIONS_PER_RACK = 3;
    const int SHELVES_PER_SECTION = 5;
    
    // Вспомогательные методы
    std::string addressToString(const CellAddress& addr) const;
    bool parseAddress(const std::string& addrStr, CellAddress& addr) const;
    bool isValidAddress(const CellAddress& addr) const;
    int getTotalCells() const;
    
public:
    Warehouse();  // конструктор: создает все пустые ячейки
    
    // Добавить товар: ADD <товар> <кол-во> <адрес>
    bool addProduct(const std::string& productName, int quantity, 
                    const std::string& addressStr, std::string& errorMsg);
    
    // Удалить товар: REMOVE <товар> <кол-во> <адрес>
    bool removeProduct(const std::string& productName, int quantity,
                       const std::string& addressStr, std::string& errorMsg);
    
    // Вывести информацию о складе: INFO
    void printInfo() const;
    
    // Методы для подсчета статистики
    double getTotalLoadPercentage() const;
    double getZoneLoadPercentage(char zone) const;
    void printOccupiedCells() const;
    void printEmptyCells() const;
};

#endif