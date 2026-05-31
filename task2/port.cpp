#include "port.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    cout << "=== Моделирование работы порта ===\n";
    
    int maxStackSize;
    cout << "Введите максимальную грузоподъемность стека (тонн):\n>>> ";
    cin >> maxStackSize;
    
    int numSections;
    cout << "Введите количество секций судна:\n>>> ";
    cin >> numSections;
    
    Port port(maxStackSize, numSections);
    
    cin.ignore();  // очищаем буфер после cin
    
    string line;
    cout << "\nДоступные команды:\n";
    cout << "  ARRIVE <идентификатор> <вес>  (например: ARRIVE C001 5)\n";
    cout << "  ARRIVE <вес>                 (автонумерация: C001, C002...)\n";
    cout << "  LOAD\n";
    cout << "  EXIT\n\n";
    
    while (true) {
        cout << ">>> ";
        if (!getline(cin, line)) break;
        
        if (line == "EXIT" || line == "exit") {
            cout << "Выход из программы...\n";
            break;
        }
        
        if (line.empty()) continue;
        
        istringstream iss(line);
        string command;
        iss >> command;
        
        if (command == "ARRIVE" || command == "arrive") {
            string token;
            iss >> token;
            
            // Пытаемся определить: число или ID?
            if (token.empty()) {
                cout << "Ошибка: неверный формат команды ARRIVE\n";
                continue;
            }
            
            // Вариант 1: ARRIVE <вес> (токен — число)
            if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
                int weight = stoi(token);
                string resultMsg;
                if (port.arriveAuto(weight, resultMsg)) {
                    cout << resultMsg << "\n";
                } else {
                    cout << resultMsg << "\n";
                }
            }
            // Вариант 2: ARRIVE <идентификатор> <вес>
            else {
                string id = token;
                int weight;
                iss >> weight;
                
                if (weight <= 0) {
                    cout << "Ошибка: вес должен быть положительным числом\n";
                    continue;
                }
                
                string errorMsg;
                if (port.arriveManual(id, weight, errorMsg)) {
                    cout << errorMsg << "\n";
                } else {
                    cout << errorMsg << "\n";
                }
            }
        }
        else if (command == "LOAD" || command == "load") {
            port.loadToShip();
        }
        else {
            cout << "Неизвестная команда. Доступно: ARRIVE, LOAD, EXIT\n";
        }
    }
    
    return 0;
}