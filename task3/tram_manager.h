#ifndef TRAM_MANAGER_H
#define TRAM_MANAGER_H

#include <string>
#include <vector>
#include <map>
#include <set>

// Структура для хранения информации о трамвае
struct Tram {
    std::string name;                    // имя трамвая
    std::vector<std::string> stops;      // список остановок по порядку
};

class TramManager {
private:
    std::map<std::string, Tram> trams;              // все трамваи (ключ - имя)
    std::map<std::string, std::set<std::string>> stopToTrams;  // остановка -> список трамваев
    
public:
    TramManager();
    
    // CREATE_TRAM tram N stop1 stop2 ... stopN
    // Создание трамвая с указанными остановками
    bool createTram(const std::string& tramName, const std::vector<std::string>& stops, 
                     std::string& errorMsg);
    
    // TRAMS_IN_STOP stop
    // Вывод всех трамваев, проходящих через остановку stop
    void tramsInStop(const std::string& stop) const;
    
    // STOPS_IN_TRAM tram
    // Вывод всех остановок трамвая. Для каждой остановки указать,
    // какие еще трамваи через нее проходят (не включая текущий)
    void stopsInTram(const std::string& tramName) const;
    
    // TRAMS
    // Отобразить все трамваи с указанием всех остановок
    void displayAllTrams() const;
};

#endif