// File: Character.h
// Lop co so TRUU TUONG cua moi thuc the chien dau.
//  - Ham thuan ao: performAction, speak
//  - virtual destructor: giai phong tui do / hieu ung / ky nang
//  - Composition : vector mInventory, mActiveEffects, mSkills
//  - static      : totalCharacters (dem so thuc the dang song)
//  - Defend (phong thu) va chien dau theo luot
#ifndef CHARACTERHEADER
#define CHARACTERHEADER

#include <iostream>
#include <string>
#include "GameSupport.h"
#include <vector>
#include "Item.h"
#include "StatusAndSkill.h"

class Character {
public:
    static int totalCharacters;
    static const int MAX_ITEMS = 6;
    static const int MAX_EFFECTS = 6;
    static int getTotalCharacters() { return totalCharacters; }

private:
    // Cam sao chep (so huu con tro dong): khai bao private, khong cai dat
    Character(const Character& other);
    Character& operator=(const Character& other);

protected:
    std::string mName;
    int mMaxHealth;
    int mHealth;
    int mMaxMana;
    int mMana;
    int mAttack;
    bool mDefending;     // đang Defend: giảm sát thương nhận trong lượt kế tiếp

    // Composition
    std::vector<Item*> mInventory;
    std::vector<Skill*> mSkills;
    std::vector<StatusEffect*> mActiveEffects;

public:
    Character(const std::string& name,
              int maxHealth = 100, int maxMana = 30,
              int attack = 10);
    virtual ~Character();

    // ===== Ham thuan ao =====
    virtual int performAction(Character& target) = 0;
    virtual void speak() const = 0;

    // ===== Getter =====
    const std::string& getName() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getMana() const;
    int getMaxMana() const;
    int getAttack() const;
    bool isAlive() const;

    // ===== Mau & MP =====
    void changeHealth(int delta);
    void increaseMaxHealth(int amount);
    void increaseAttack(int amount);
    void restoreFull();
    void changeMana(int delta);
    int takeDamage(int rawDamage);   // nhận sát thương; Defend giảm sát thương

    // Moi don danh hop le deu gay sat thuong theo cong thuc thong thuong.
    int hitTarget(Character& target, int rawDamage,
                  const std::string& action);

    // Phong thu: nhan 1/2 sat thuong den dau luot sau, hoi 6 MP
    void defend();
    void endDefend();
    void heal(int amount);           // nap chong 1: hoi so HP can thi
    void heal(double ratioOfMax);    // nap chong 2: hoi ty le (0,1] HP toi da

    // ===== Tui do =====
    bool addItem(Item* item);        // false neu tui day
    int itemCount() const;
    Item* itemAt(int index) const;
    void useItem(int index);         // Potion: dung xong xoa
    void printInventory() const;

    // ===== Hieu ung trang thai =====
    void addStatusEffect(StatusEffect* effect);
    // Goi dau luot: ap dung moi hieu ung, giam thoi luong, xoa hieu ung het han.
    // Tra ve false neu bi Choang (mat luot).
    bool processTurnEffects();
    int activeEffectCount() const;

    // ===== Ky nang =====
    bool addSkill(Skill* skill);
    int skillCount() const;
    Skill* skillAt(int index) const;
    int castSkill(int index, Character& target);

    // ===== In trang thai (iomanip) =====
    void printStatus() const;

};

#endif
