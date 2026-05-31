#include "tram_manager.h"
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

using namespace std;

// Функция для разбора команды CREATE_TRAM
// Формат: CREATE_TRAM tram N stop1 stop2 ... stopN
bool parseCreateCommand(const string& line, string& tramName, vector<string>& stops, string& errorMsg) {
    istringstream iss(line);
    string command;
    iss >> command;  // "CREATE_TRAM"
    
    if (command != "CREATE_TRAM") {
        errorMsg = "Неверная команда";
        return false;
    }
    
    iss >> tramName;
    if (tramName.empty()) {
        errorMsg = "Не указано имя трамвая";
        return false;
    }
    
    int numStops;
    iss >> numStops;
    if (numStops < 2) {
        errorMsg = "Количество остановок должно быть не менее 2";
        return false;
    }
    
    stops.clear();
    for (int i = 0; i < numStops; i++) {
        string stop;
        iss >> stop;
        if (stop.empty()) {
            errorMsg = "Не указана остановка номер " + to_string(i + 1);
            return false;
        }
        stops.push_back(stop);
    }
    
    // Проверяем, что количество считанных остановок совпадает с N
    if ((int)stops.size() != numStops) {
        errorMsg = "Указано количество остановок " + to_string(numStops) + 
                   ", но фактически передано " + to_string(stops.size());
        return false;
    }
    
    return true;
}

int main() {
    TramManager manager;
    string line;
    
    cout << "=== СИСТЕМА УПРАВЛЕНИЯ ТРАМВАЙНЫМИ МАРШРУТАМИ ===\n\n";
    cout << "Доступные команды:\n";
    cout << "  1. CREATE_TRAM <имя> <N> <остановка1> <остановка2> ... <остановкаN>\n";
    cout << "     Пример: CREATE_TRAM A 3 Центр Вокзал Университет\n\n";
    cout << "  2. TRAMS_IN_STOP <остановка>\n";
    cout << "     Пример: TRAMS_IN_STOP Вокзал\n\n";
    cout << "  3. STOPS_IN_TRAM <имя_трамвая>\n";
    cout << "     Пример: STOPS_IN_TRAM A\n\n";
    cout << "  4. TRAMS\n";
    cout << "     Отобразить все трамваи\n\n";
    cout << "  5. EXIT - выход из программы\n";
    cout << "================================================\n\n";
    
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        
        if (line == "EXIT" || line == "exit") {
            cout << "Выход из программы...\n";
            break;
        }
        
        if (line.empty()) continue;
        
        // Определяем тип команды по первому слову
        istringstream iss(line);
        string command;
        iss >> command;
        
        if (command == "CREATE_TRAM") {
            string tramName;
            vector<string> stops;
            string errorMsg;
            
            if (parseCreateCommand(line, tramName, stops, errorMsg)) {
                string resultMsg;
                if (manager.createTram(tramName, stops, resultMsg)) {
                    cout << "OK: " << resultMsg << "\n";
                } else {
                    cout << "ERROR: " << resultMsg << "\n";
                }
            } else {
                cout << "Ошибка парсинга: " << errorMsg << "\n";
                cout << "Формат: CREATE_TRAM <имя> <N> <остановка1> ... <остановкаN>\n";
            }
        }
        else if (command == "TRAMS_IN_STOP") {
            string stop;
            iss >> stop;
            if (stop.empty()) {
                cout << "Ошибка: не указана остановка. Формат: TRAMS_IN_STOP <остановка>\n";
                continue;
            }
            manager.tramsInStop(stop);
        }
        else if (command == "STOPS_IN_TRAM") {
            string tramName;
            iss >> tramName;
            if (tramName.empty()) {
                cout << "Ошибка: не указано имя трамвая. Формат: STOPS_IN_TRAM <имя>\n";
                continue;
            }
            manager.stopsInTram(tramName);
        }
        else if (command == "TRAMS") {
            manager.displayAllTrams();
        }
        else {
            cout << "Неизвестная команда: " << command << "\n";
            cout << "Доступные команды: CREATE_TRAM, TRAMS_IN_STOP, STOPS_IN_TRAM, TRAMS, EXIT\n";
        }
    }
    
    return 0;
}