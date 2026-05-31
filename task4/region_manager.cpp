#include "region_manager.h"
#include <iostream>
#include <sstream>

using namespace std;

RegionManager::RegionManager() {
    // конструктор пустой
}

string RegionManager::changeRegion(const string& region, const string& center) {
    // Проверка: существует ли уже такой регион
    if (regionToCenter.find(region) != regionToCenter.end()) {
        return "Ошибка: Регион " + region + " уже создан";
    }
    
    // Проверка: не является ли центр уже админцентром другого региона
    if (centerToRegion.find(center) != centerToRegion.end()) {
        string existingRegion = centerToRegion[center];
        return "Ошибка: " + center + " уже является административным центром региона " + existingRegion;
    }
    
    // Создаем новый регион
    regionToCenter[region] = center;
    centerToRegion[center] = region;
    
    return "Новый регион " + region + " с административным центром " + center;
}

string RegionManager::renameCenter(const string& oldCenter, const string& newCenter) {
    // Проверка: попытка переименовать в то же название
    if (oldCenter == newCenter) {
        return "Ошибка: Нельзя переименовать " + oldCenter + " в то же название";
    }
    
    // Проверка: существует ли старый центр
    if (centerToRegion.find(oldCenter) == centerToRegion.end()) {
        return "Ошибка: Административный центр " + oldCenter + " не найден";
    }
    
    // Проверка: не занят ли новый центр другим регионом
    if (centerToRegion.find(newCenter) != centerToRegion.end()) {
        string existingRegion = centerToRegion[newCenter];
        return "Ошибка: " + newCenter + " уже является административным центром региона " + existingRegion;
    }
    
    // Получаем регион, которому принадлежит старый центр
    string region = centerToRegion[oldCenter];
    
    // Удаляем старую запись
    centerToRegion.erase(oldCenter);
    
    // Добавляем новую запись
    centerToRegion[newCenter] = region;
    
    // Обновляем в map регионов
    regionToCenter[region] = newCenter;
    
    return "Административный центр " + oldCenter + " переименован в " + newCenter;
}

string RegionManager::aboutRegion(const string& region) const {
    auto it = regionToCenter.find(region);
    
    if (it == regionToCenter.end()) {
        return "Ошибка: Регион " + region + " не найден";
    }
    
    return "Регион " + region + " имеет административный центр " + it->second;
}

string RegionManager::allRegions() const {
    if (regionToCenter.empty()) {
        return "Нет созданных регионов";
    }
    
    stringstream ss;
    bool first = true;
    
    for (const auto& pair : regionToCenter) {
        if (!first) {
            ss << ", ";
        }
        ss << pair.first << " - " << pair.second;
        first = false;
    }
    
    return ss.str();
}