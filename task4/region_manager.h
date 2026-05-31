#ifndef REGION_MANAGER_H
#define REGION_MANAGER_H

#include <string>
#include <map>

class RegionManager {
private:
    // регион -> административный центр
    std::map<std::string, std::string> regionToCenter;
    
    // административный центр -> регион (для проверки уникальности)
    std::map<std::string, std::string> centerToRegion;
    
public:
    RegionManager();
    
    // CHANGE region center - создание региона с административным центром
    // Возвращает сообщение для вывода пользователю
    std::string changeRegion(const std::string& region, const std::string& center);
    
    // RENAME old_center new_center - переименование административного центра
    std::string renameCenter(const std::string& oldCenter, const std::string& newCenter);
    
    // ABOUT region - вывод административного центра региона
    std::string aboutRegion(const std::string& region) const;
    
    // ALL - вывод всех регионов и их центров
    std::string allRegions() const;
};

#endif