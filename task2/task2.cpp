#include "port.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>

using namespace std;

// Конструктор
Port::Port(int maxStackCap, int numSections) {
    maxStackSize = maxStackCap;
    numShipSections = numSections;
    nextContainerNum = 1;  // начинаем с C001
}

// Генерация следующего ID: C001, C002, C003...
string Port::getNextContainerId() {
    stringstream ss;
    ss << "C" << setw(3) << setfill('0') << nextContainerNum;
    nextContainerNum++;
    return ss.str();
}

// Поиск первого стека, куда поместится контейнер
// Возвращает индекс стека или -1, если ни один не подходит
int Port::findStackForWeight(int weight) {
    for (size_t i = 0; i < stacks.size(); i++) {
        if (stacks[i].currentWeight + weight <= stacks[i].maxCapacity) {
            return i;  // первый подходящий
        }
    }
    return -1;  // ни один не подходит
}

// Ручной ввод с указанием ID 
bool Port::arriveManual(const string& id, int weight, string& errorMsg) {
    if (weight <= 0) {
        errorMsg = "Ошибка: вес должен быть положительным";
        return false;
    }
    
    if (weight > maxStackSize) {
        errorMsg = "Ошибка: вес контейнера превышает максимальную грузоподъемность стека";
        return false;
    }
    
    // Ищем подходящий стек
    int stackIndex = findStackForWeight(weight);
    
    // Если нет подходящего — создаем новый
    if (stackIndex == -1) {
        ContainerStack newStack;
        newStack.currentWeight = 0;
        newStack.maxCapacity = maxStackSize;
        stacks.push_back(newStack);
        stackIndex = stacks.size() - 1;
    }
    
    // Кладем контейнер в стек
    Container cont;
    cont.id = id;
    cont.weight = weight;
    
    stacks[stackIndex].containers.push(cont);
    stacks[stackIndex].currentWeight += weight;
    
    errorMsg = "Контейнер " + id + " размещен в стек " + to_string(stackIndex + 1);
    return true;
}

// Автоматическая нумерация 
bool Port::arriveAuto(int weight, string& resultMsg) {
    string id = getNextContainerId();
    string errorMsg;
    bool success = arriveManual(id, weight, errorMsg);
    resultMsg = errorMsg;  // errorMsg уже содержит сообщение о размещении
    return success;
}

// Основная логика LOAD: распределение контейнеров по секциям судна
void Port::loadToShip() {
    // 1. Собираем ВСЕ контейнеры из стеков в порядке LIFO
    vector<Container> allContainers;
    
    for (auto& stack : stacks) {
        vector<Container> stackContainers;
        
        // Извлекаем из стека (последний пришел — первый ушел)
        while (!stack.containers.empty()) {
            stackContainers.push_back(stack.containers.top());
            stack.containers.pop();
        }
        
        // Переворачиваем, чтобы сохранить порядок извлечения
        // (первый извлеченный из стека будет первым в векторе)
        reverse(stackContainers.begin(), stackContainers.end());
        
        // Добавляем в общий список
        allContainers.insert(allContainers.end(), 
                            stackContainers.begin(), 
                            stackContainers.end());
    }
    
    // 2. Инициализируем секции
    vector<ShipSection> sections(numShipSections);
    for (int i = 0; i < numShipSections; i++) {
        sections[i].totalWeight = 0;
    }
    
    // 3. Распределяем контейнеры в секции
    // ПО ВАЖНОМУ ЗАМЕЧАНИЮ: в примере порядок C004, C001 для секции 1
    // Это значит, что контейнеры из allContainers идут в прямом порядке
    // (как они были извлечены из стеков)
    
    for (const auto& container : allContainers) {
        // Ищем секцию с наименьшей текущей суммой веса
        int bestSection = 0;
        for (int i = 1; i < numShipSections; i++) {
            if (sections[i].totalWeight < sections[bestSection].totalWeight) {
                bestSection = i;
            }
        }
        
        // Добавляем контейнер в лучшую секцию
        sections[bestSection].totalWeight += container.weight;
        sections[bestSection].containerIds.push_back(container.id);
    }
    
    // 4. Выводим результат
    cout << "\n========== РЕЗУЛЬТАТ ПОГРУЗКИ ==========\n";
    for (int i = 0; i < numShipSections; i++) {
        cout << "Секция " << (i + 1) << " (" << sections[i].totalWeight << " тонн): ";
        for (size_t j = 0; j < sections[i].containerIds.size(); j++) {
            if (j > 0) cout << ", ";
            cout << sections[i].containerIds[j];
        }
        cout << "\n";
    }
    cout << "========================================\n";
    
    // Очищаем стеки (после погрузки они пусты)
    stacks.clear();
}