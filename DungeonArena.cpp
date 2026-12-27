#include "GameSupport.h"
// File: DungeonArena.cpp
#include "DungeonArena.h"
#include <iostream>
#include "HeroesAndBoss.h"
#include "Item.h"

const int DungeonArena::MAX_FLOOR = 5;
const int DungeonArena::MINION_HP = 26;
const int DungeonArena::MINION_HP_STEP = 8;
const int DungeonArena::MINION_ATK = 5;
const int DungeonArena::MINION_ATK_STEP = 1;
const int DungeonArena::BOSS_HP = 150;
const int DungeonArena::BOSS_ATK = 10;

DungeonArena::DungeonArena() : mFloor(1) {}
DungeonArena::~DungeonArena() { clearEnemies(); }

int DungeonArena::getFloor() const { return mFloor; }
void DungeonArena::setFloor(int f) { mFloor = f; }
bool DungeonArena::isLastFloor() const { return mFloor >= MAX_FLOOR; }
Character* DungeonArena::enemyAt(int index) const { return mEnemies[index]; }
int DungeonArena::enemyCount() const { return (int)mEnemies.size(); }

int DungeonArena::livingEnemyCount() const {
    int n = 0;
    for (const Character* e : mEnemies) {
        if (e->isAlive()) n++;
    }
    return n;
}

void DungeonArena::clearEnemies() {
    for (Character* e : mEnemies) {
        delete e;                    // virtual destructor
    }
    mEnemies.clear();
}

// Tao quai thong thuong (lop Enemy: chi co don danh thuong, khong co ky nang).
Character* DungeonArena::createMinion(int number) const {
    int f = mFloor;
    std::string n = intToString(number);
    int hp = MINION_HP + MINION_HP_STEP * (f - 1);
    int atk = MINION_ATK + MINION_ATK_STEP * (f - 1);
    return new Enemy("Arena Monster " + n, hp, 0, atk);
}

// Man 1-3: mFloor quai nho. Man 4 va 5: 3 quai nho. Man 5 co them 1 trum
// (nam cuoi mang).
void DungeonArena::spawnEnemies() {
    clearEnemies();
    int minions = (mFloor < 4) ? mFloor : 3;
    for (int i = 0; i < minions; i++) mEnemies.push_back(createMinion(i + 1));
    if (isLastFloor()) {
        mEnemies.push_back(new AmoebaBoss("AMOEBA BOSS", BOSS_HP, 40, BOSS_ATK));
    }
    std::cout << ">> Floor " << mFloor << ": " << mEnemies.size()
              << (mEnemies.size() == 1 ? " enemy appears" : " enemies appear");
    if (isLastFloor()) std::cout << " (BOSS!)";
    std::cout << "." << std::endl;
}
