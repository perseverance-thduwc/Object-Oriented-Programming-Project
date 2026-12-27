#ifndef GAMEHEADER
#define GAMEHEADER
#include <string>
#include "GameSupport.h"
#include "Character.h"
#include "DungeonArena.h"

class Game {
public:
    static const int PHASE_BATTLE = 1;
    static const int PHASE_OVER = 4;
private:
    Character* mHero;
    DungeonArena mArena;
    int mPhase;
    int mTurn;
    int mCleared;
    Game(const Game&);
    Game& operator=(const Game&);
    Character* activeHero() const;
    void requirePhase(int, const std::string&) const;
    void requireEnemy(int) const;
    void startFloor();
    void beginHeroTurn();
    void endHeroAction();
    void enemyPhase();
    void floorWon();
    void heroDown();
public:
    Game();
    ~Game();
    void newGame();
    int getPhase() const;
    int getTurn() const;
    int getCleared() const;
    Character* getHero() const;
    const DungeonArena& getArena() const;
    bool isVictory() const;
    void getResult(int&, int&, char&) const;
    void attack(int enemy);
    void useSkill(int skill, int enemy);
    void useItem(int index);
    void defend();
};
#endif
