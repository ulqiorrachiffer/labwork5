#ifndef PORT_H
#define PORT_H

#include <string>
#include <vector>
#include <stack>

// Структура контейнера
struct Container {
    std::string id;   // C001, C002 и т.д.
    int weight;       // вес в тоннах
};

// Стек контейнеров (один стек на складе)
struct ContainerStack {
    std::stack<Container> containers;  // сами контейнеры (LIFO)
    int currentWeight;                  // текущий вес в стеке
    int maxCapacity;                    // максимальная грузоподъемность
};

// Секция судна
struct ShipSection {
    int totalWeight;                    // общий вес погруженных контейнеров
    std::vector<std::string> containerIds;  // ID в порядке погрузки
};

class Port {
private:
    std::vector<ContainerStack> stacks;  // все стеки на складе
    int maxStackSize;                    // макс. грузоподъемность одного стека (вводит пользователь)
    int nextContainerNum;                // следующий номер контейнера (C001, C002...)
    int numShipSections;                 // количество секций судна
    
    // Вспомогательные методы
    std::string getNextContainerId();    // генерирует C001, C002...
    int findStackForWeight(int weight);  // ищет первый подходящий стек
    
public:
    Port(int maxStackCap, int numSections);  // конструктор
    
    // ARRIVE <id> <weight> — ручной ввод ID 
    bool arriveManual(const std::string& id, int weight, std::string& errorMsg);
    
    // ARRIVE <weight> — автонумерация 
    bool arriveAuto(int weight, std::string& resultMsg);
    
    // LOAD — распределение по секциям судна
    void loadToShip();
};

#endif