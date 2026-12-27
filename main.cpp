// File: main.cpp
// Arena Text-based RPG (console) - PHY10609 / PET10001
// Giao dien dong lenh: moi luat choi nam trong lop Game (core/Game.*).
#include <iostream>
#include <string>
#include "Game.h"
#include "GameSupport.h"
using namespace std;

// ----------------------------------------------------------------------------
// Doc so nguyen trong [lo, hi], nhap sai thi hoi lai
// ----------------------------------------------------------------------------
int readInt(int lo, int hi) {
    int value;
    while (true) {
        cout << "> ";
        if (cin >> value && value >= lo && value <= hi) return value;
        if (cin.eof()) throw GameException("Input ended.");
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "  Enter a number from " << lo << " to " << hi << "." << endl;
    }
}

// ----------------------------------------------------------------------------
// Hien thi
// ----------------------------------------------------------------------------
void printBattlefield(const Game& game) {
    const DungeonArena& arena = game.getArena();
    cout << endl << "=============== FLOOR " << arena.getFloor() << " | TURN "
         << game.getTurn() << " ===============" << endl;
    cout << " HERO:" << endl;
    game.getHero()->printStatus();
    cout << " ENEMIES:" << endl;
    for (int i = 0; i < arena.enemyCount(); i++) {
        arena.enemyAt(i)->printStatus();
    }
}

// Chon muc tieu trong so quai con song, tra ve chi so (hoac -1 neu huy)
int chooseTarget(const Game& game) {
    const DungeonArena& arena = game.getArena();
    int alive = 0, last = -1;
    for (int i = 0; i < arena.enemyCount(); i++) {
        if (arena.enemyAt(i)->isAlive()) { alive++; last = i; }
    }
    if (alive == 1) return last;             // chi con 1 quai -> tu chon

    cout << "  Choose a target (0 = cancel):" << endl;
    for (int i = 0; i < arena.enemyCount(); i++) {
        if (arena.enemyAt(i)->isAlive()) {
            cout << "   " << (i + 1) << ". " << arena.enemyAt(i)->getName()
                 << " HP[" << arena.enemyAt(i)->getHealth() << "]" << endl;
        }
    }
    while (true) {
        int pick = readInt(0, arena.enemyCount());
        if (pick == 0) return -1;
        if (arena.enemyAt(pick - 1)->isAlive()) return pick - 1;
        cout << "  That enemy is dead." << endl;
    }
}

// ----------------------------------------------------------------------------
// Tung pha
// ----------------------------------------------------------------------------
void phaseBattle(Game& game) {
    printBattlefield(game);
    Character* me = game.getHero();
    cout << endl << "--- " << me->getName() << "'s turn ---" << endl;
    cout << " 1. Attack   2. Skills   3. Items   4. Defend" << endl;
    int choice = readInt(1, 4);

    try {
        if (choice == 1) {
            int t = chooseTarget(game);
            if (t >= 0) game.attack(t);
        } else if (choice == 2) {
            cout << "  Choose a skill (0 = cancel):" << endl;
            for (int s = 0; s < me->skillCount(); s++) {
                cout << "   " << (s + 1) << ". "
                     << me->skillAt(s)->getDescription() << endl;
            }
            int s = readInt(0, me->skillCount());
            if (s == 0) return;
            int t = chooseTarget(game);
            if (t >= 0) game.useSkill(s - 1, t);
        } else if (choice == 3) {
            me->printInventory();
            if (me->itemCount() == 0) return;
            cout << "  Choose an item (0 = cancel):" << endl;
            int k = readInt(0, me->itemCount());
            if (k > 0) game.useItem(k - 1);
        } else {
            game.defend();
        }
    } catch (GameException& ex) {
        cout << "  [Error] " << ex.what() << endl;
    }
}

void showResult(const Game& game) {
    int raw, curved;
    char letter;
    game.getResult(raw, curved, letter);
    cout << endl << "================= RESULT =================" << endl;
    cout << (game.isVictory() ? "VICTORY!" : "DEFEAT!") << endl;
    cout << "Floors cleared : " << game.getCleared() << "/" << DungeonArena::MAX_FLOOR << endl;
    cout << "Hero alive     : " << (game.getHero()->isAlive() ? 1 : 0) << "/1" << endl;
    cout << "Raw score      : " << raw << endl;
    cout << "Curved score   : " << curved << " (+10%)" << endl;
    cout << "Grade          : " << letter << endl;
}

// ----------------------------------------------------------------------------
int main() {
    try {
        while (true) {
            cout << endl << "====== ARENA TEXT-BASED RPG ======" << endl;
            cout << " 1. Play   0. Quit" << endl;
            if (readInt(0, 1) == 0) break;

            Game game;           // ham dung bat dau man 1
            while (game.getPhase() != Game::PHASE_OVER) {
                switch (game.getPhase()) {
                case Game::PHASE_BATTLE:      phaseBattle(game); break;
                }
            }
            showResult(game);
        }
    }
    catch (GameException& ex) {
        cout << "[Game error] " << ex.what() << endl;
    }
    catch (...) {
        cout << "[Unknown error]" << endl;
    }
    return 0;
}
