#include "GameSupport.h"
#include "Game.h"
#include "HeroesAndBoss.h"
#include "BattleGrade.h"
#include <iostream>
using namespace std;

Game::Game() : mHero(0), mPhase(PHASE_BATTLE), mTurn(1), mCleared(0) { newGame(); }
Game::~Game() { delete mHero; mHero = 0; mArena.clearEnemies(); }

void Game::newGame() {
    delete mHero; mHero = 0;
    mArena.clearEnemies();
    mArena.setFloor(1);
    mHero = new PlayerCharacter("Hero", 180, 50, 20);
    mHero->addItem(new Potion("Health Potion", 10, 60, 20));
    mHero->addItem(new Potion("Mana Potion", 10, 20, 60));
    mPhase = PHASE_BATTLE;
    mTurn = 1;
    mCleared = 0;
    startFloor();
}

int Game::getPhase() const { return mPhase; }
int Game::getTurn() const { return mTurn; }
int Game::getCleared() const { return mCleared; }
Character* Game::getHero() const { return mHero; }
const DungeonArena& Game::getArena() const { return mArena; }
Character* Game::activeHero() const { return mHero; }
bool Game::isVictory() const { return mCleared >= DungeonArena::MAX_FLOOR; }

void Game::getResult(int& raw, int& curved, char& letter) const {
    CurvedActivity grade;
    grade.setPercentage(1.10);
    grade.setScore(mCleared * 16.0 + (mHero != 0 && mHero->isAlive() ? 6.0 : 0.0));
    raw = (int)grade.getRawScore();
    curved = (int)grade.getScore();
    letter = grade.getLetterGrade();
}

void Game::requirePhase(int phase, const std::string& what) const {
    if (mPhase != phase) throw GameException("You cannot " + what + " right now.");
}
void Game::requireEnemy(int enemy) const {
    if (enemy < 0 || enemy >= mArena.enemyCount() || !mArena.enemyAt(enemy)->isAlive())
        throw GameException("Invalid target.");
}

void Game::startFloor() {
    mArena.spawnEnemies();
    mArena.enemyAt(mArena.enemyCount() - 1)->speak();
    mTurn = 1;
    mPhase = PHASE_BATTLE;
    beginHeroTurn();
}

void Game::beginHeroTurn() {
    Character* hero = activeHero();
    while (true) {
        if (mArena.livingEnemyCount() == 0) { floorWon(); return; }
        if (!hero->isAlive()) { heroDown(); return; }
        hero->endDefend();
        bool canAct = hero->processTurnEffects();
        if (!hero->isAlive()) { heroDown(); return; }
        if (canAct) return;
        enemyPhase();
        mTurn++;
    }
}

void Game::endHeroAction() {
    if (mArena.livingEnemyCount() == 0) { floorWon(); return; }
    enemyPhase();
    mTurn++;
    beginHeroTurn();
}

void Game::enemyPhase() {
    Character* hero = activeHero();
    cout << "--- Enemy turn ---" << endl;
    for (int i = 0; i < mArena.enemyCount(); i++) {
        Character* enemy = mArena.enemyAt(i);
        if (!enemy->isAlive() || !hero->isAlive()) continue;
        if (!enemy->processTurnEffects() || !enemy->isAlive()) continue;
        enemy->performAction(*hero);
    }
}

void Game::floorWon() {
    mCleared++;
    cout << "*** Floor " << mArena.getFloor() << " cleared! ***" << endl;
    if (mCleared >= DungeonArena::MAX_FLOOR) {
        mArena.clearEnemies();
        mPhase = PHASE_OVER;
        return;
    }
    Character* hero = activeHero();
    hero->increaseMaxHealth(20);
    hero->increaseAttack(3);
    hero->restoreFull();
    cout << "  [PROGRESS] Hero gains +3 ATK and +20 MAX HP." << endl;
    cout << "  [PROGRESS] Hero fully recovers HP and MP." << endl;
    mArena.setFloor(mArena.getFloor() + 1);
    startFloor();
}

void Game::heroDown() {
    cout << "  " << activeHero()->getName() << " has fallen!" << endl;
    mArena.clearEnemies();
    mPhase = PHASE_OVER;
}

void Game::attack(int enemy) {
    requirePhase(PHASE_BATTLE, "attack");
    requireEnemy(enemy);
    activeHero()->performAction(*mArena.enemyAt(enemy));
    endHeroAction();
}
void Game::useSkill(int skill, int enemy) {
    requirePhase(PHASE_BATTLE, "use a skill");
    requireEnemy(enemy);
    activeHero()->castSkill(skill, *mArena.enemyAt(enemy));
    endHeroAction();
}
void Game::useItem(int index) {
    requirePhase(PHASE_BATTLE, "use an item");
    Character* hero = activeHero();
    if (index < 0 || index >= hero->itemCount()) throw GameException("Invalid inventory slot.");
    bool isPotion = hero->itemAt(index)->getItemType() == "Potion";
    hero->useItem(index);
    if (isPotion) endHeroAction();
}
void Game::defend() {
    requirePhase(PHASE_BATTLE, "defend");
    activeHero()->defend();
    endHeroAction();
}
