#pragma once
#include <vector>
#include <string>
#include "Rooms.h"
using namespace std;

class Game {
    int turns;
    int suspicion;
    bool hasPliers;
    bool foundRing;
    bool turnConsumed;
    vector<Room*> rooms;
    vector<string> history;

    string houseMap = R"(
+--------------------------------------------------------------+
|                                                              |
|  +-----------+      +------------------+   +-------------+  |
|  |   서재    |      |       거실       |   |    안방     |  |
|  | ========  |      |                  |   | [========]  |  |
|  |           |      |  [==========]    |   |             |  |
|  |   +---+   |      |                  |   |    +--+     |  |
|  +-----+-----+      +---------+--------+   +------+------+  |
|                                                              |
|                         복도                                 |
|                                                              |
|  +-----------------+      +------------+   +------------+   |
|  |      주방       |      |  화장실    |   |    현관    |   |
|  | +---+           |      |  +--+      |   |  +------+  |   |
|  | |   | ========  |      |  +--+      |   |  |      |  |   |
|  |                 |      |   (  )     |   |  +------+  |   |
|  +-----------------+      +------------+   +------------+   |
|                                                              |
+--------------------------------------------------------------+
)";

public:
    Game();
    ~Game();
    string getDayPhase(int turn);
    int getTodayTurns(int turn);
    void showHistory();
    void showDayIntro(int turn);
    void showStartScreen();
    void specialInvestigate(Room* current, Object& result);
    void play();
    void showEnding();
};