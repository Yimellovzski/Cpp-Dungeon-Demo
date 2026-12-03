#pragma once
#include "ui.hpp"
#include "entities.hpp"
#include <vector>
#include <memory>
#include <map>
#include <string>
#include <fstream>

class CYAGame {
private:
    std::unique_ptr<NcursesContext> ctx;
    std::vector<std::unique_ptr<UIElement>> uiElements;
    
    DialoguePanel* diagPtr = nullptr;
    ActionBox* choiceBoxes[4] = {nullptr, nullptr, nullptr, nullptr}; 
    InfoPanel* invPanelPtr = nullptr;
    InfoPanel* hpPanelPtr = nullptr;
    MapPanel* mapPanelPtr = nullptr;
    
    std::map<std::string, Room> worldMap;
    std::string currentRoomId;
    bool isRunning = true;
    bool isMessageActive = false;

    void buildUI(); 

public:
    Player player;
    Room& getRoom(const std::string& roomId) { return worldMap[roomId]; }
    CYAGame();
    
    void saveGame(const std::string& filename = "savegame.txt");
    void loadGame(const std::string& filename = "savegame.txt");
       
    void addRoom(const Room& room);
    void loadRoom(const std::string& roomId);
    void showMessage(const std::string& msg); 
    void quit();
    
    void run(); 
};
