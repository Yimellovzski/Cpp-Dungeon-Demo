#pragma once
#include <string>
#include <vector>
#include <algorithm>
#include <map>
#include <functional>

struct Player {
    int hp = 100;
    int maxHp = 100;
    
    std::map<std::string, int> items;        
    std::vector<std::string> accessories;    
    std::vector<std::string> spells;

    void addItem(const std::string& name, int count = 1) {
        items[name] += count;
    }

    bool hasItem(const std::string& name) const {
        return items.find(name) != items.end() && items.at(name) > 0;
    }

    void addAccessory(const std::string& name) {
        if (!hasAccessory(name)) {
            accessories.push_back(name);
        }
    }

    bool hasAccessory(const std::string& name) const {
        return std::find(accessories.begin(), accessories.end(), name) != accessories.end();
    }
};

struct Choice {
    std::string buttonText;           
    std::function<void()> onSelect;   
};

struct Enemy {
    std::string name;
    int hp;
    int maxHp;
    
    bool isAlive() const { return hp > 0; }
};

struct Room {
    std::string id;
    std::string description;
    int mapX = 0;          
    int mapY = 0;          
    int floor = 0;         
    bool isMenu = false;
    bool isLooted = false;
    Enemy enemy;
    std::map<int, Choice> choices;
};
