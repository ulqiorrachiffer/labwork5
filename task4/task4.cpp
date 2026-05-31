#include "region_manager.h"
#include <iostream>
#include <string>
#include <sstream>

using namespace std;

int main() {
    RegionManager manager;
    string line;
    int n;
    
    cout << "=== СИСТЕМА УПРАВЛЕНИЯ РЕГИОНАМИ ===\n\n";
    cout << "Введите количество запросов (N):\n>>> ";
    cin >> n;
    cin.ignore();  // очищаем буфер после cin
    
    cout << "\n";
    
    for (int i = 0; i < n; i++) {
        cout << ">>> ";
        if (!getline(cin, line)) break;
        
        if (line.empty()) {
            i--;  // пустую строку не считаем
            continue;
        }
        
        istringstream iss(line);
        string command;
        iss >> command;
        
        if (command == "CHANGE") {
            string region, center;
            iss >> region >> center;
            
            if (region.empty() || center.empty()) {
                cout << "Ошибка: неверный формат. Используйте: CHANGE <регион> <центр>\n";
            } else {
                string result = manager.changeRegion(region, center);
                cout << result << "\n";
            }
        }
        else if (command == "RENAME") {
            string oldCenter, newCenter;
            iss >> oldCenter >> newCenter;
            
            if (oldCenter.empty() || newCenter.empty()) {
                cout << "Ошибка: неверный формат. Используйте: RENAME <старый_центр> <новый_центр>\n";
            } else {
                string result = manager.renameCenter(oldCenter, newCenter);
                cout << result << "\n";
            }
        }
        else if (command == "ABOUT") {
            string region;
            iss >> region;
            
            if (region.empty()) {
                cout << "Ошибка: неверный формат. Используйте: ABOUT <регион>\n";
            } else {
                string result = manager.aboutRegion(region);
                cout << result << "\n";
            }
        }
        else if (command == "ALL") {
            string result = manager.allRegions();
            cout << result << "\n";
        }
        else {
            cout << "Неизвестная команда: " << command << "\n";
            cout << "Доступные команды: CHANGE, RENAME, ABOUT, ALL\n";
        }
    }
    
    return 0;
}