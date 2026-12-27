// File: DungeonArena.h
// Dau truong 5 man: man 1-3 co n quai nho, man 4 co 3 quai nho,
// man 5 co 3 quai nho + 1 trum. Quai tao bang mang con tro dong Character**.
#ifndef DUNGEONARENAHEADER
#define DUNGEONARENAHEADER

#include <vector>
#include "Character.h"

class DungeonArena {
public:
    static const int MAX_FLOOR;        // 5 man
    static const int MINION_HP;        // HP quai nho o man 1
    static const int MINION_HP_STEP;   // HP cong them moi man
    static const int MINION_ATK;       // ATK quai nho o man 1
    static const int MINION_ATK_STEP;  // ATK cong them moi man
    static const int BOSS_HP;
    static const int BOSS_ATK;

private:
    int mFloor;
    std::vector<Character*> mEnemies;  // so huu: delete trong clearEnemies()

    // Cam sao chep
    DungeonArena(const DungeonArena& other);
    DungeonArena& operator=(const DungeonArena& other);

    Character* createMinion(int number) const;

public:
    DungeonArena();
    ~DungeonArena();

    int getFloor() const;
    void setFloor(int f);
    bool isLastFloor() const;

    void spawnEnemies();               // cap phat quai cho man hien tai
    void clearEnemies();               // giai phong quai

    Character* enemyAt(int index) const;
    int enemyCount() const;
    int livingEnemyCount() const;
};

#endif
