#pragma once
#include <string>
#include <map>
#include <functional>
#include <chrono>
#include <ncurses.h>

class NcursesContext {
public:
    NcursesContext();
    ~NcursesContext();
};

class UIElement {
public:
    bool isVisible = true;
    virtual ~UIElement() = default;
    virtual void draw() const = 0;
    virtual void update() = 0;
    virtual bool handleKey(int key) = 0;
    virtual bool handleMouse(int mx, int my) = 0;
};

class DialoguePanel : public UIElement {
private:
    int x, y, w, h;
    std::string defaultText;
    std::string currentText;
    int colorPair;
    bool isWaitingForEnter = false; 

public:
    DialoguePanel(int x, int y, int w, int h, int color, std::string defText);
    void setTemporaryText(const std::string& text);
    void setDefaultText(const std::string& text); 
    
    void update() override {} 
    void draw() const override;
    bool handleKey(int key) override { return false; }
    bool handleMouse(int mx, int my) override { return false; }
};

class ActionBox : public UIElement {
private:
    int x, y, w, h;
    std::string title;
    int colorPair;
    std::map<int, std::function<void()>> keybinds;
    std::function<void()> onClick;

    bool contains(int mouseX, int mouseY) const;

public:
    ActionBox(int x, int y, int w, int h, std::string title, int color);
    void bindKey(int key, std::function<void()> action);
    void setOnClick(std::function<void()> action);
    void setTitle(const std::string& newTitle); 
    void clearBinds(); 
    
    void update() override {}
    void draw() const override;
    bool handleKey(int key) override;
    bool handleMouse(int mx, int my) override;
};

class InfoPanel : public UIElement {
private:
    int x, y, w, h;
    std::string title;
    int colorPair;
    std::function<std::vector<std::string>()> dataFetcher; 

public:
    InfoPanel(int x, int y, int w, int h, std::string title, int color);
    void setDataFetcher(std::function<std::vector<std::string>()> fetcher);
    
    void update() override {}
    void draw() const override;
    bool handleKey(int key) override { return false; }
    bool handleMouse(int mx, int my) override { return false; }
};

class MapPanel : public UIElement {
private:
    int x, y, w, h;
    int colorPair;
    int pX, pY, pFloor; 

    void safeDraw(int drawX, int drawY, chtype ch) const;
    void drawConnection(int x1, int y1, int x2, int y2) const;
    void drawNode(int nX, int nY, chtype icon, bool isCurrent) const;

public:
    MapPanel(int x, int y, int w, int h, int color);
    void updateLocation(int playerX, int playerY, int floor);
    
    void update() override {}
    void draw() const override;
    bool handleKey(int key) override { return false; }
    bool handleMouse(int mx, int my) override { return false; }
};
