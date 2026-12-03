#include "../include/game.hpp"
#include <ncurses.h>

CYAGame::CYAGame() {
    ctx = std::make_unique<NcursesContext>();
    buildUI();
}

void CYAGame::buildUI() {
    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    // 1. Dialogue Panel
    auto dialogue = std::make_unique<DialoguePanel>(2, max_y - 10, max_x - 4, 8, 3, "");
    diagPtr = dialogue.get();
    uiElements.push_back(std::move(dialogue));

    // 2. Player HP Panel
    auto hpPanel = std::make_unique<InfoPanel>(2, 1, 20, 5, "Health", 5);
    hpPanelPtr = hpPanel.get();
    hpPanel->setDataFetcher([this]() {
        return std::vector<std::string>{
            "HP: " + std::to_string(player.hp) + " / " + std::to_string(player.maxHp)
        };
    });
    uiElements.push_back(std::move(hpPanel));

    // 3. Map Panel (Now occupies the large central space)
    auto mapPanel = std::make_unique<MapPanel>(48, 1, max_x - 76, max_y - 12, 6);
    mapPanelPtr = mapPanel.get();
    uiElements.push_back(std::move(mapPanel));

    // 4. Inventory Panel (Now stretches vertically down the entire right side)
    auto invPanel = std::make_unique<InfoPanel>(max_x - 26, 1, 24, max_y - 12, "INVENTORY", 2);
    invPanelPtr = invPanel.get(); 
    
    invPanel->setDataFetcher([this]() {
        std::vector<std::string> lines;
        
        if (!player.accessories.empty()) {
            lines.push_back("[Equipment]");
            for (const auto& acc : player.accessories) {
                lines.push_back("- " + acc);
            }
            lines.push_back(""); 
        }
        
        lines.push_back("[Items]");
        if (player.items.empty()) {
            lines.push_back("(Empty)");
        } else {
            for (const auto& [itemName, count] : player.items) {
                lines.push_back(itemName + " x" + std::to_string(count));
            }
        }
        return lines;
    });

    uiElements.push_back(std::move(invPanel));

    // 5. Action Boxes in a 2x2 Grid
    int gridStartX = 2;
    int gridStartY = 7;
    int boxWidth = 22;
    int boxHeight = 5;
    int padding = 2;

    for (int i = 0; i < 4; ++i) {
        int col = i % 2; 
        int row = i / 2; 
        
        int xPos = gridStartX + (col * (boxWidth + padding));
        int yPos = gridStartY + (row * (boxHeight + padding));

        auto box = std::make_unique<ActionBox>(xPos, yPos, boxWidth, boxHeight, "", 4);
        choiceBoxes[i] = box.get();
        uiElements.push_back(std::move(box));
    }
}

void CYAGame::addRoom(const Room& room) {
    worldMap[room.id] = room;
}

void CYAGame::showMessage(const std::string& msg) {
    diagPtr->setTemporaryText(msg);
    isMessageActive = true; 
}
void CYAGame::quit() {
    isRunning = false;
}

void CYAGame::loadRoom(const std::string& roomId) {
    currentRoomId = roomId;
    Room& room = worldMap[roomId];

    mapPanelPtr->updateLocation(room.mapX, room.mapY, room.floor);
    
    if (room.isMenu) {
        hpPanelPtr->isVisible = false;
        invPanelPtr->isVisible = false;
        mapPanelPtr->isVisible = false; 
    } else {
        hpPanelPtr->isVisible = true;
        mapPanelPtr->isVisible = player.hasAccessory("Map");
    }

    clear(); 
    diagPtr->setDefaultText(room.description);
    
    for (int i = 0; i < 4; ++i) {
        choiceBoxes[i]->clearBinds();
        choiceBoxes[i]->setTitle(""); 
    }

    int boxIndex = 0;
    for (const auto& [key, choice] : room.choices) {
        if (boxIndex >= 4) break; 
        
        choiceBoxes[boxIndex]->setTitle(choice.buttonText);
        choiceBoxes[boxIndex]->bindKey(key, choice.onSelect);
        choiceBoxes[boxIndex]->setOnClick(choice.onSelect);
        
        if (key >= 'a' && key <= 'z') {
            choiceBoxes[boxIndex]->bindKey(key - 32, choice.onSelect);
        }
        
        boxIndex++;
    }
}

void CYAGame::run() {
    MEVENT event;
    while (isRunning) {
        if (player.hp <= 0 && currentRoomId != "game_over" && currentRoomId != "title") {
            player.hp = 0; 
            loadRoom("game_over");
        }

        if (!worldMap[currentRoomId].isMenu) {
            mapPanelPtr->isVisible = player.hasAccessory("Map");
        }

        for (auto& el : uiElements) el->update();

        erase(); 
        for (const auto& el : uiElements) {
            if (el->isVisible) el->draw(); 
        }
        refresh();
        
        int ch = getch(); 
        if (ch == ERR) continue;

        if (isMessageActive) {
            if (ch == '\n' || ch == '\r' || ch == KEY_ENTER || ch == ' ') {
                isMessageActive = false;
                diagPtr->setDefaultText(worldMap[currentRoomId].description);
            }
            continue; 
        }

        if (ch == '\t') {
            invPanelPtr->isVisible = !invPanelPtr->isVisible;
            clear();
            continue; 
        }

        if (ch == 27) {
            set_escdelay(25);
            quit();
            continue;
        }
        if (ch == KEY_MOUSE) {
            if (getmouse(&event) == OK && (event.bstate & (BUTTON1_CLICKED | BUTTON1_PRESSED))) {
                for (auto& el : uiElements) {
                    if (el->handleMouse(event.x, event.y)) break;
                }
            }
        } else {
            for (auto& el : uiElements) {
                if (el->handleKey(ch)) break;
            }
        }
    }
}

void CYAGame::saveGame(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        showMessage("Error: Could not access the disk to save.");
        return;
    }
    
    file << currentRoomId << "\n";
    file << player.hp << "\n";
    
    file << player.items.size() << "\n";
    for (const auto& [name, count] : player.items) {
        file << name << "\n" << count << "\n";
    }
    
    file << player.accessories.size() << "\n";
    for (const auto& acc : player.accessories) {
        file << acc << "\n";
    }
    
    file.close();
    showMessage("Game Saved Successfully!");
}

void CYAGame::loadGame(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        showMessage("No save file found!");
        return;
    }
    
    std::string loadedRoom;
    std::getline(file, loadedRoom);
    file >> player.hp;
    
    size_t itemCount;
    file >> itemCount;
    file.ignore(); 
    
    player.items.clear(); 
    for (size_t i = 0; i < itemCount; ++i) {
        std::string name;
        int count;
        std::getline(file, name);
        file >> count;
        file.ignore();
        player.items[name] = count;
    }
    
    size_t accCount;
    file >> accCount;
    file.ignore();
    
    player.accessories.clear();
    for (size_t i = 0; i < accCount; ++i) {
        std::string acc;
        std::getline(file, acc);
        player.accessories.push_back(acc);
    }
    
    file.close();
    
    loadRoom(loadedRoom);
    showMessage("Game Loaded Successfully.");
}
