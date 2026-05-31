#include "tram_manager.h"
#include <iostream>
#include <algorithm>
#include <sstream>

using namespace std;

TramManager::TramManager() {
    // конструктор пустой, данные будут заполняться через CREATE_TRAM
}

// Создание нового трамвая
bool TramManager::createTram(const string& tramName, const vector<string>& stops, string& errorMsg) {
    // Проверка: существует ли уже трамвай с таким именем
    if (trams.find(tramName) != trams.end()) {
        errorMsg = "Ошибка: трамвай с именем \"" + tramName + "\" уже существует";
        return false;
    }
    
    // Проверка: должно быть хотя бы 2 остановки (начало и конец)
    if (stops.size() < 2) {
        errorMsg = "Ошибка: трамвай должен проходить минимум через 2 остановки";
        return false;
    }
    
    // Проверка: остановки не должны быть пустыми
    for (const auto& stop : stops) {
        if (stop.empty()) {
            errorMsg = "Ошибка: название остановки не может быть пустым";
            return false;
        }
    }
    //Проверка:не должно быть одинаковых остановок подряд
    for (size_t i = 0; i < stops.size() - 1; i++) {
        if (stops[i] == stops[i + 1]) {
            errorMsg = "Ошибка: остановка \"" + stops[i] + "\" повторяется подряд (бессмысленный маршрут)";
            return false;
        }
    }
    //Проверка: все остановки должны быть уникальными
    set<string> uniqueStops(stops.begin(), stops.end());
    if (uniqueStops.size() != stops.size()) {
        errorMsg = "Ошибка: в маршруте есть повторяющиеся остановки (трамвай не может дважды проезжать одну остановку)";
        return false;
    }
    
    // Создаем трамвай
    Tram newTram;
    newTram.name = tramName;
    newTram.stops = stops;
    
    // Сохраняем трамвай
    trams[tramName] = newTram;
    
    // Обновляем индекс остановка -> трамваи
    for (const auto& stop : stops) {
        stopToTrams[stop].insert(tramName);
    }
    
    errorMsg = "Трамвай \"" + tramName + "\" успешно создан с " + to_string(stops.size()) + " остановками";
    return true;
}

// Вывод всех трамваев, проходящих через остановку
void TramManager::tramsInStop(const string& stop) const {
    cout << "\n========== ТРАМВАИ НА ОСТАНОВКЕ \"" << stop << "\" ==========\n";
    
    auto it = stopToTrams.find(stop);
    if (it == stopToTrams.end() || it->second.empty()) {
        cout << "  Через остановку \"" << stop << "\" не проезжает ни один трамвай\n";
        return;
    }
    
    cout << "  Трамваи: ";
    bool first = true;
    for (const auto& tramName : it->second) {
        if (!first) cout << ", ";
        cout << tramName;
        first = false;
    }
    cout << "\n";
    cout << "============================================================\n";
}

// Вывод всех остановок трамвая с указанием других трамваев на каждой остановке
void TramManager::stopsInTram(const string& tramName) const {
    cout << "\n========== МАРШРУТ ТРАМВАЯ \"" << tramName << "\" ==========\n";
    
    // Проверяем, существует ли трамвай
    auto tramIt = trams.find(tramName);
    if (tramIt == trams.end()) {
        cout << "  Ошибка: трамвай \"" << tramName << "\" не найден\n";
        cout << "========================================================\n";
        return;
    }
    
    const Tram& tram = tramIt->second;
    
    // Для каждой остановки трамвая
    for (size_t i = 0; i < tram.stops.size(); i++) {
        const string& stop = tram.stops[i];
        
        // Получаем все трамваи на этой остановке
        auto stopIt = stopToTrams.find(stop);
        
        cout << "  " << (i + 1) << ". " << stop << "\n";
        
        if (stopIt != stopToTrams.end()) {
            // Собираем другие трамваи (не включая текущий)
            vector<string> otherTrams;
            for (const auto& otherTram : stopIt->second) {
                if (otherTram != tramName) {
                    otherTrams.push_back(otherTram);
                }
            }
            
            if (!otherTrams.empty()) {
                cout << "     (также здесь проходят: ";
                for (size_t j = 0; j < otherTrams.size(); j++) {
                    if (j > 0) cout << ", ";
                    cout << otherTrams[j];
                }
                cout << ")\n";
            } else {
                cout << "     (только этот трамвай)\n";
            }
        }
    }
    cout << "==========================================================\n";
}

// Вывод всех трамваев с их остановками
void TramManager::displayAllTrams() const {
    cout << "\n================== ВСЕ ТРАМВАИ ==================\n";
    
    if (trams.empty()) {
        cout << "  Нет созданных трамваев\n";
        cout << "================================================\n";
        return;
    }
    
    for (const auto& pair : trams) {
        const Tram& tram = pair.second;
        cout << "\n  Трамвай: " << tram.name << "\n";
        cout << "    Остановки: ";
        
        for (size_t i = 0; i < tram.stops.size(); i++) {
            if (i > 0) cout << " -> ";
            cout << tram.stops[i];
        }
        cout << "\n";
        
        // Дополнительная информация: через сколько остановок проезжает
        cout << "    Количество остановок: " << tram.stops.size() << "\n";
    }
    cout << "\n================================================\n";
}