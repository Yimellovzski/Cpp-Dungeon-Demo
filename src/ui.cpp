#include "../include/ui.hpp"
#include <sstream>
#include <ncurses.h>

NcursesContext::NcursesContext() {
    initscr();
    raw();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0);
    timeout(50); 
    mousemask(ALL_MOUSE_EVENTS | REPORT_MOUSE_POSITION, NULL);
    if (has_colors()) {
        start_color();
        // Removed use_default_colors() to force solid backgrounds
        init_pair(1, COLOR_WHITE, COLOR_BLACK);
        init_pair(2, COLOR_CYAN, COLOR_BLACK);
        init_pair(3, COLOR_GREEN, COLOR_BLACK);
        init_pair(4, COLOR_YELLOW, COLOR_BLACK);
        init_pair(5, COLOR_RED, COLOR_BLACK);
        init_pair(6, COLOR_WHITE, COLOR_BLACK); // Replaces the transparent pair
    }
    
    // Force the entire terminal window to be painted solid black
    bkgd(COLOR_PAIR(6));
}

NcursesContext::~NcursesContext() {
    endwin();
}

DialoguePanel::DialoguePanel(int x, int y, int w, int h, int color, std::string defText)
    : x(x), y(y), w(w), h(h), colorPair(color), defaultText(std::move(defText)) {
    currentText = defaultText;
}

void DialoguePanel::setTemporaryText(const std::string& text) {
    currentText = text;
    isWaitingForEnter = true; 
}

void DialoguePanel::setDefaultText(const std::string& text) {
    defaultText = text;
    currentText = text;
    isWaitingForEnter = false;
}

void DialoguePanel::draw() const {
    attron(COLOR_PAIR(colorPair));
    mvaddch(y, x, ACS_ULCORNER);
    mvaddch(y, x + w - 1, ACS_URCORNER);
    mvaddch(y + h - 1, x, ACS_LLCORNER);
    mvaddch(y + h - 1, x + w - 1, ACS_LRCORNER);
    for (int j = 1; j < w - 1; ++j) {
        mvaddch(y, x + j, ACS_HLINE);
        mvaddch(y + h - 1, x + j, ACS_HLINE);
    }
    for (int i = 1; i < h - 1; ++i) {
        mvaddch(y + i, x, ACS_VLINE);
        mvaddch(y + i, x + w - 1, ACS_VLINE);
    }
    for (int i = 1; i < h - 1; ++i) {
        for (int j = 1; j < w - 1; ++j) {
            mvaddch(y + i, x + j, ' ');
        }
    }
    int currentY = y + 2;
    std::istringstream stream(currentText);
    std::string line;
    
    while (std::getline(stream, line) && currentY < y + h - 2) { 
        mvwprintw(stdscr, currentY++, x + 2, "%s", line.c_str());
    }

    if (isWaitingForEnter) {
        attron(A_BLINK | A_BOLD);
        mvwprintw(stdscr, y + h - 2, x + w - 20, "[ Press Enter ]");
        attroff(A_BLINK | A_BOLD);
    }
    attroff(COLOR_PAIR(colorPair));
}

ActionBox::ActionBox(int x, int y, int w, int h, std::string title, int color)
    : x(x), y(y), w(w), h(h), title(std::move(title)), colorPair(color) {}

bool ActionBox::contains(int mouseX, int mouseY) const {
    return (mouseX >= x && mouseX < x + w) && (mouseY >= y && mouseY < y + h);
}

void ActionBox::bindKey(int key, std::function<void()> action) { keybinds[key] = action; }
void ActionBox::setOnClick(std::function<void()> action) { onClick = action; }
void ActionBox::setTitle(const std::string& newTitle) { title = newTitle; }
void ActionBox::clearBinds() { keybinds.clear(); onClick = nullptr; }

void ActionBox::draw() const {
    attron(COLOR_PAIR(colorPair));
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            mvaddch(y + i, x + j, ' ');
        }
    }
    mvwprintw(stdscr, y + (h / 2), x + (w - title.length()) / 2, "%s", title.c_str());
    attroff(COLOR_PAIR(colorPair));
}

bool ActionBox::handleKey(int key) {
    auto it = keybinds.find(key);
    if (it != keybinds.end()) {
        auto action = it->second; 
        action();                 
        return true;
    }
    return false;
}

bool ActionBox::handleMouse(int mx, int my) {
    if (contains(mx, my)) {
        if (onClick) {
            auto action = onClick; 
            action();              
        }
        return true;
    }
    return false;
}

InfoPanel::InfoPanel(int x, int y, int w, int h, std::string title, int color)
    : x(x), y(y), w(w), h(h), title(std::move(title)), colorPair(color) {}

void InfoPanel::setDataFetcher(std::function<std::vector<std::string>()> fetcher) {
    dataFetcher = fetcher;
}

void InfoPanel::draw() const {
    attron(COLOR_PAIR(colorPair));
    
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            mvaddch(y + i, x + j, ' ');
        }
    }
    
    mvwprintw(stdscr, y + 1, x + (w - title.length()) / 2, "%s", title.c_str());
    
    if (dataFetcher) {
        std::vector<std::string> lines = dataFetcher();
        for (size_t i = 0; i < lines.size() && i < (size_t)(h - 3); ++i) {
            mvwprintw(stdscr, y + 3 + i, x + 2, "%s", lines[i].c_str());
        }
    }
    
    attroff(COLOR_PAIR(colorPair));
}

MapPanel::MapPanel(int x, int y, int w, int h, int color) 
    : x(x), y(y), w(w), h(h), colorPair(color) {}

void MapPanel::updateLocation(int playerX, int playerY, int floor) {
    pX = playerX; pY = playerY; pFloor = floor;
}

void MapPanel::safeDraw(int relX, int relY, chtype ch) const {
    int drawX = x + (w / 2) + relX;
    int drawY = y + (h / 2) + relY;
    if (drawX > x && drawX < x + w - 1 && drawY > y + 1 && drawY < y + h - 1) {
        mvwaddch(stdscr, drawY, drawX, ch);
    }
}

void MapPanel::drawConnection(int x1, int y1, int x2, int y2) const {
    if (y1 == y2) { 
        for (int i = std::min(x1, x2) + 1; i < std::max(x1, x2); ++i) 
            safeDraw(i - pX, y1 - pY, ACS_HLINE);
    } else if (x1 == x2) { 
        for (int i = std::min(y1, y2) + 1; i < std::max(y1, y2); ++i) 
            safeDraw(x1 - pX, i - pY, ACS_VLINE);
    }
}

void MapPanel::drawNode(int nX, int nY, chtype icon, bool isCurrent) const {
    if (isCurrent) attron(A_BOLD | COLOR_PAIR(3));
    safeDraw(nX - pX, nY - pY, icon);
    if (isCurrent) attroff(A_BOLD | COLOR_PAIR(3));
}

void MapPanel::draw() const {
    attron(COLOR_PAIR(colorPair));
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) { mvwaddch(stdscr, y + i, x + j, ' '); }
    }
    mvwprintw(stdscr, y + 1, x + (w - 3) / 2, "MAP");

    if (pFloor == 0) { 
        drawConnection(0, 0, 24, 0);   
        drawConnection(16, 0, 16, 4);  
        drawConnection(24, 0, 24, -4); 
        drawConnection(24, 0, 24, 4);  
        
        drawNode(0, 0, ACS_DIAMOND, (pX == 0 && pY == 0));     
        drawNode(8, 0, ACS_DIAMOND, (pX == 8 && pY == 0));     
        drawNode(16, 4, ACS_DIAMOND, (pX == 16 && pY == 4));   
        drawNode(24, 0, ACS_DIAMOND, (pX == 24 && pY == 0));   
        drawNode(24, -4, ACS_DIAMOND, (pX == 24 && pY == -4)); 
    } 
    else if (pFloor == 1) { 
        drawConnection(24, 0, 32, 0);  
        drawConnection(24, 0, 24, 4);  
        drawConnection(24, 0, 24, -4); 
        
        drawNode(24, -4, ACS_UARROW, false); 
        drawNode(24, 0, ACS_DIAMOND, (pX == 24 && pY == 0));   
        drawNode(32, 0, ACS_DIAMOND, (pX == 32 && pY == 0));   
        drawNode(24, 4, ACS_DIAMOND, (pX == 24 && pY == 4));   
    }
    attroff(COLOR_PAIR(colorPair));
}
